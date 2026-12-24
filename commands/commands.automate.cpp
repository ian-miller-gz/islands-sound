// SPDX-License-Identifier: AGPL-3.0-or-later
#include "commands.automate.hpp"

#include <format>

#include "../graph.hpp"
#include "../inventory.hpp"
#include "../render.hpp"
#include "../timeline.hpp"

namespace {
using namespace SOUND;
namespace AUTOMATE = SOUND::COMMANDS::AUTOMATE;
using AUTOMATE::Seat;

auto turns(const ARRANGEMENT::TRACK::LANE::Clip &clip) -> const Vector<Turn> & {
  static const Vector<Turn> nothing;
  const Vector<Stock> &stocks = INVENTORY::held().stocks;
  return clip.stock < stocks.size() ? stocks[clip.stock].turns : nothing;
}

auto numbered(const ARRANGEMENT::TRACK::Lane &lane, Whole number) -> Whole {
  for (Whole clip = 0; clip < lane.clips.size(); ++clip)
    for (const Turn &turn : ::turns(lane.clips[clip]))
      if (turn.number == number) return clip;
  return NONE;
}

auto only(const ARRANGEMENT::TRACK::Lane &lane) -> Whole {
  Whole number = NONE;
  for (const ARRANGEMENT::TRACK::LANE::Clip &clip : lane.clips)
    for (const Turn &turn : ::turns(clip)) {
      if (number != NONE && number != turn.number) return NONE;
      number = turn.number;
    }
  return number;
}

}  // namespace

auto SOUND::COMMANDS::AUTOMATE::holder(const String &node) -> Whole {
  const String root = GRAPH::rooted(node) ? node : GRAPH::claimed(node);
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  for (Whole track = 0; track < tracks.size() && !root.empty(); ++track)
    if (tracks[track].root == root) return track;
  return NONE;
}

auto SOUND::COMMANDS::AUTOMATE::named(const Address &address) -> String {
  const String name = GRAPH::INSTANCE::named(address.node, address.parameter);
  if (GRAPH::rooted(address.node)) return name;
  return std::format("{} {}", name, address.node);
}

auto SOUND::COMMANDS::AUTOMATE::standing(const Address &address) -> Seat {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  for (Whole track = 0; track < tracks.size(); ++track)
    for (Whole lane = 0; lane < tracks[track].lanes.size(); ++lane) {
      const ARRANGEMENT::TRACK::Lane &held = tracks[track].lanes[lane];
      if (held.kind != KIND::CONTROL) continue;
      const Whole clip = ::numbered(held, address.parameter);
      if (clip != NONE && RENDER::governs(track, lane) == address.node)
        return {track, lane, clip};
    }
  return {};
}

auto SOUND::COMMANDS::AUTOMATE::driven(Whole track, Whole lane) -> Address {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (track >= tracks.size() || lane >= tracks[track].lanes.size()) return {};
  const ARRANGEMENT::TRACK::Lane &held = tracks[track].lanes[lane];
  if (held.kind != KIND::CONTROL) return {};
  const Whole number = ::only(held);
  const String node = number == NONE ? String() : RENDER::governs(track, lane);
  if (number >= GRAPH::INSTANCE::parameters(node)) return {};
  return {.node = node, .parameter = number};
}
