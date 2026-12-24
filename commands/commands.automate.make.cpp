// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../commands.hpp"
#include "../graph.hpp"
#include "../history.hpp"
#include "../inventory.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "commands.automate.hpp"
#include "commands.sounding.hpp"

namespace {
using namespace SOUND;
using COMMANDS::AUTOMATE::Seat;

constexpr STRING::Hot ACT = "automate";
constexpr Whole BARS = 8;

auto bare(const ARRANGEMENT::Track &track, Whole lane) -> Flag {
  const ARRANGEMENT::TRACK::Lane &held = track.lanes[lane];
  if (held.kind != KIND::CONTROL || !held.map.empty()) return false;
  if (!held.clips.empty() || !held.outtakes.empty()) return false;
  for (const Wire &wire : GRAPH::held().wires)
    if (wire.from == track.root && wire.out == lane) return false;
  return true;
}

auto laid(Whole track) -> Whole {
  const ARRANGEMENT::Track &held = TIMELINE::held().tracks[track];
  for (Whole lane = 0; lane < held.lanes.size(); ++lane)
    if (::bare(held, lane)) return lane;
  return COMMANDS::laned(track, KIND::CONTROL);
}

auto reach() -> Whole {
  const Whole bars = ::BARS * METRE * PULSES;
  return std::max(TIMELINE::ended(), TRANSPORT::framed(bars));
}

auto stocked(const Address &address, Whole frames) -> Whole {
  AUDIO::PLUGIN::Control described;
  if (!GRAPH::INSTANCE::described(address.node, address.parameter, described))
    return NONE;
  const Float value = COMMANDS::sounded(address).value;
  const Whole stock = INVENTORY::add(
    GRAPH::INSTANCE::named(address.node, address.parameter), KIND::CONTROL);
  if (stock == NONE) return NONE;
  INVENTORY::length(stock, frames);
  INVENTORY::turn(
    stock,
    {.number = address.parameter, .value = PLUGIN::placed(described, value)});
  return stock;
}

auto placed(Whole track, Whole lane, Whole stock, Whole frames) -> Whole {
  const ARRANGEMENT::TRACK::LANE::Clip span = {
    .stock = stock, .frames = frames};
  const Whole placement = TIMELINE::place(INVENTORY::held(), track, lane, span);
  if (placement == NONE) return NONE;
  HISTORY::record(
    {.act = ::ACT,
     .placements = {
       {.track = track, .lane = lane, .placement = placement, .span = span}}});
  return placement;
}

}  // namespace

auto SOUND::COMMANDS::AUTOMATE::make(const Address &address) -> Seat {
  if (const Seat stood = standing(address); stood.lane != NONE) return stood;
  const Whole track = holder(address.node);
  if (track == NONE) return {};
  const Whole frames = ::reach();
  const Whole stock = ::stocked(address, frames);
  if (stock == NONE) return {};
  HISTORY::begin();
  Seat seat = {.track = track, .lane = ::laid(track)};
  if (seat.lane != NONE) {
    mapped(track, seat.lane, address.node);
    seat.placement = ::placed(track, seat.lane, stock, frames);
  }
  HISTORY::act(::ACT);
  HISTORY::end();
  return seat;
}
