// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../commands.hpp"
#include "../kind.hpp"
#include "../render.hpp"
#include "../timeline.hpp"
#include "commands.ride.hpp"

namespace {
using namespace SOUND;
using ARRANGEMENT::TRACK::Lane;
using ARRANGEMENT::TRACK::LANE::Clip;

auto lanes(Whole track) -> const Vector<Lane> & {
  return TIMELINE::held().tracks[track].lanes;
}

auto turned(const Lane &lane, Whole number) -> Flag {
  const Vector<Stock> &stocks = INVENTORY::held().stocks;
  return std::ranges::any_of(lane.clips, [&](const Clip &clip) {
    return clip.stock < stocks.size() &&
           std::ranges::contains(
             stocks[clip.stock].turns, number, &Turn::number);
  });
}

}  // namespace

auto SOUND::COMMANDS::RIDE::lane(const Ridden &ridden) -> Whole {
  Whole named = NONE;
  for (Whole at = 0; at < ::lanes(ridden.track).size(); ++at) {
    const Lane &held = ::lanes(ridden.track)[at];
    if (held.kind != KIND::CONTROL) continue;
    if (RENDER::governs(ridden.track, at) != ridden.address.node) continue;
    if (::turned(held, ridden.address.parameter)) return at;
    if (held.name == ridden.name) named = at;
  }
  if (named != NONE) return named;
  return COMMANDS::laned(
    ridden.track, KIND::CONTROL, ridden.name, ridden.address.node);
}
