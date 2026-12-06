// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../inventory.hpp"
#include "../timeline.hpp"
#include "spectrum.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::SPECTRUM;
using ARRANGEMENT::TRACK::LANE::Clip;
using ARRANGEMENT::TRACK::LANE::Tune;

constexpr Whole KEPT = 8;

struct Key {
  Whole stock = NONE, stirred = NONE;
  Clip clip;
  Whole size = 0, scale = 0, bands = 0;
};

struct Kept {
  Key key;
  Picture picture;
  Whole age = 0;
};

Vector<Kept> kept(KEPT);
Whole stamp = 0;
Key wanted, posted;
const Picture blank;

auto matched(const Tune &one, const Tune &other) -> Flag {
  return one.at == other.at && one.frames == other.frames &&
         one.cents == other.cents;
}

auto same(const Key &one, const Key &other) -> Flag {
  return one.stock == other.stock && one.stirred == other.stirred &&
         one.clip.ratio == other.clip.ratio &&
         one.clip.cents == other.clip.cents &&
         std::ranges::equal(one.clip.tunes, other.clip.tunes, ::matched) &&
         one.size == other.size && one.scale == other.scale &&
         one.bands == other.bands;
}

void file(const Key &key, Picture &&picture) {
  Kept &oldest = *std::ranges::min_element(::kept, {}, &Kept::age);
  oldest = {.key = key, .picture = std::move(picture), .age = ++::stamp};
}

void tend() {
  if (!DESK::idle()) return;
  if (::posted.stock != NONE) ::file(::posted, DESK::take());
  ::posted = std::exchange(::wanted, Key{});
  if (::posted.stock == NONE) return;
  ::posted.stirred = INVENTORY::stirred(::posted.stock);
  const TIMELINE::Derived source =
    TIMELINE::derived(::posted.stock, ::posted.clip);
  if (source.pending) return (void)(::wanted = std::exchange(::posted, Key{}));
  const Take *take = source.take;
  DESK::post(
    {.folded = take == nullptr ? Vector<Float>{} : folded(*take),
     .settings = {.size = ::posted.size, .scale = ::posted.scale},
     .bands = ::posted.bands});
}

void drop(Whole stock, Whole stirred) {
  for (Kept &slot : ::kept)
    if (slot.key.stock == stock && slot.key.stirred != stirred) slot = {};
}

}  // namespace

auto SOUND::SPECTRUM::GET::picture(
  Whole stock, const Clip &clip, const Settings &settings,
  Whole bands) -> const Picture & {
  const ::Key key = {
    .stock = stock,
    .stirred = INVENTORY::stirred(stock),
    .clip = clip,
    .size = settings.size,
    .scale = settings.scale,
    .bands = bands};
  ::drop(stock, key.stirred);
  ::tend();
  for (const Kept &slot : ::kept)
    if (slot.picture.ready && ::same(slot.key, key)) return slot.picture;
  if (!::same(::posted, key)) ::wanted = key;
  return ::blank;
}
