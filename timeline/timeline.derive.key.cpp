// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../inventory.hpp"
#include "timeline.derive.hpp"
#include "timeline.doors.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::TIMELINE::DERIVE;
using ARRANGEMENT::TRACK::LANE::Clip;

Vector<Entry> cache;

auto same(const Tune &one, const Tune &other) -> Flag {
  return one.at == other.at && one.frames == other.frames &&
         one.cents == other.cents;
}

}  // namespace

auto SOUND::TIMELINE::DERIVE::Recipe::operator==(const Recipe &other) const
  -> bool {
  return stock == other.stock && ratio == other.ratio && cents == other.cents &&
         stirred == other.stirred &&
         std::ranges::equal(tunes, other.tunes, ::same);
}

auto SOUND::TIMELINE::DERIVE::neutral(const Clip &clip) -> Flag {
  const Clip plain;
  return clip.ratio == plain.ratio && clip.cents == plain.cents &&
         clip.tunes.empty();
}

auto SOUND::TIMELINE::DERIVE::keyed(Whole stock, const Clip &clip) -> Recipe {
  return {stock, clip.ratio, clip.cents, clip.tunes, INVENTORY::stirred(stock)};
}

auto SOUND::TIMELINE::DERIVE::found(const Recipe &key) -> const Entry * {
  for (const Entry &entry : ::cache)
    if (entry.key == key) return &entry;
  return nullptr;
}

auto SOUND::TIMELINE::DERIVE::bare(Whole stock) -> Flag {
  const Vector<Stock> &stocks = INVENTORY::held().stocks;
  if (stock >= stocks.size()) return true;
  const Samples &lanes = stocks[stock].take.lanes;
  return lanes.empty() || lanes[0].empty();
}

auto SOUND::TIMELINE::DERIVE::entries() -> Vector<Entry> & { return ::cache; }

auto SOUND::TIMELINE::DERIVE::wanted(const Recipe &key) -> Flag {
  if (key.stirred != INVENTORY::stirred(key.stock) || bare(key.stock))
    return false;
  for (const ARRANGEMENT::Track &track : TIMELINE::held().tracks)
    for (const ARRANGEMENT::TRACK::Lane &lane : track.lanes)
      for (const Clip &clip : lane.clips)
        if (clip.stock == key.stock && keyed(clip.stock, clip) == key)
          return true;
  return false;
}
