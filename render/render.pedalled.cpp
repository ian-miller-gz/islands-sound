// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../control.hpp"
#include "../inventory.hpp"
#include "../kind.hpp"
#include "../timeline.hpp"
#include "render.governs.hpp"

auto SOUND::RENDER::pedalled(Whole track, Whole lane) -> Flag {
  const ARRANGEMENT::TRACK::Lane &held =
    TIMELINE::held().tracks[track].lanes[lane];
  if (held.kind != KIND::CONTROL || !governs(track, lane).empty()) return false;
  const Vector<Stock> &stocks = INVENTORY::held().stocks;
  return std::ranges::any_of(
    held.clips, [&](const ARRANGEMENT::TRACK::LANE::Clip &clip) {
      return clip.stock < stocks.size() &&
             std::ranges::contains(
               stocks[clip.stock].turns, Whole{CONTROL::PEDAL}, &Turn::number);
    });
}
