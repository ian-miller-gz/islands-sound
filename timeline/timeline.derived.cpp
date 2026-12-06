// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../stretch.hpp"
#include "timeline.derive.hpp"
#include "timeline.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::TIMELINE::DERIVE;
using ARRANGEMENT::TRACK::LANE::Clip;

Vector<Entry> cache;

auto neutral(const Clip &clip) -> Flag {
  const Clip plain;
  return clip.ratio == plain.ratio && clip.cents == plain.cents &&
         clip.tunes.empty();
}

auto same(const Tune &one, const Tune &other) -> Flag {
  return one.at == other.at && one.frames == other.frames &&
         one.cents == other.cents;
}

auto keyed(Whole stock, const Clip &clip) -> Recipe {
  return {stock, clip.ratio, clip.cents, clip.tunes, INVENTORY::stirred(stock)};
}

auto spans(const Vector<Tune> &tunes) -> Vector<STRETCH::Span> {
  Vector<STRETCH::Span> spans;
  for (const Tune &tune : tunes)
    spans.push_back(
      {.at = tune.at, .frames = tune.frames, .cents = tune.cents});
  return spans;
}

auto found(const Recipe &key) -> const Entry * {
  for (const Entry &entry : ::cache)
    if (entry.key == key) return &entry;
  return nullptr;
}

auto answered(Whole stock, const Clip &clip, Flag wait) -> TIMELINE::Derived {
  const Inventory &pool = INVENTORY::held();
  if (stock >= pool.stocks.size()) return {};
  if (::neutral(clip))
    return {&pool.stocks[stock].take, &PEAKS::GET::level(stock)};
  const Recipe key = ::keyed(stock, clip);
  if (const Entry *entry = ::found(key); entry != nullptr)
    return {&entry->take, &entry->level};
  if (!wait) {
    want(key);
    return {.pending = true};
  }
  std::erase_if(::cache, [](const Entry &one) { return !wanted(one.key); });
  const Entry &entry =
    ::cache.emplace_back(make(key, pool.stocks[stock].take));
  return {&entry.take, &entry.level};
}

}  // namespace

auto SOUND::TIMELINE::DERIVE::Recipe::operator==(const Recipe &other) const -> bool {
  return stock == other.stock && ratio == other.ratio &&
         cents == other.cents && stirred == other.stirred &&
         std::ranges::equal(tunes, other.tunes, ::same);
}

auto SOUND::TIMELINE::DERIVE::entries() -> Vector<Entry> & { return ::cache; }

auto SOUND::TIMELINE::DERIVE::make(
  const Recipe &key, const Take &take, STRETCH::Halt halt) -> Entry {
  Entry entry = {.key = key, .take = {}, .level = {}};
  entry.take = STRETCH::stretched(
    key.tunes.empty() ? take : STRETCH::spliced(take, ::spans(key.tunes), halt),
    key.ratio, key.cents, halt);
  if (halt == nullptr || !halt->load()) entry.level = PEAKS::level(entry.take);
  return entry;
}

auto SOUND::TIMELINE::DERIVE::wanted(const Recipe &key) -> Flag {
  if (key.stirred != INVENTORY::stirred(key.stock)) return false;
  for (const ARRANGEMENT::Track &track : TIMELINE::held().tracks)
    for (const ARRANGEMENT::TRACK::Lane &lane : track.lanes)
      for (const Clip &clip : lane.clips)
        if (clip.stock == key.stock && ::keyed(clip.stock, clip) == key)
          return true;
  return false;
}

auto SOUND::TIMELINE::derived(Whole stock, const Clip &clip) -> Derived {
  return ::answered(stock, clip, !DERIVE::deferred());
}

auto SOUND::TIMELINE::derive(Whole stock, const Clip &clip) -> Derived {
  return ::answered(stock, clip, true);
}
