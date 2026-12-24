// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../graph.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "commands.change.laid.hpp"
#include "commands.internal.hpp"
#include "commands.quiet.hpp"

auto SOUND::COMMANDS::severed(const Vector<Wire> &stood) -> Graph {
  Graph cut;
  for (const Wire &wire : stood)
    if (!std::ranges::contains(GRAPH::held().wires, wire))
      cut.wires.push_back(wire);
  return cut;
}

auto SOUND::COMMANDS::kept(Change change, const String &said) -> Flag {
  const String stood = stated(change);
  const Vector<Placement> laid = CHANGE::laid(change);
  const Vector<Placement> shelved = CHANGE::laid(change, true);
  const Vector<Wire> wires = GRAPH::held().wires;
  const CHANGE::Carry carry = CHANGE::carrying(change);
  const Flag written = state(change, change.now);
  change.stood = stood;
  if (written)
    HISTORY::record(
      {.act = change.word,
       .said = said,
       .verb = Edit::CHANGED,
       .relaid = CHANGE::relaid(laid),
       .shelved = CHANGE::relaid(shelved, true),
       .parted = severed(wires),
       .changes = {change}});
  CHANGE::carried(carry, written);
  return written;
}

auto SOUND::COMMANDS::named(Whole track, Whole lane, const String &name)
  -> Flag {
  return kept(
    {.word = HISTORY::WORD::NAME,
     .at = lane == NONE ? std::format("{}", track)
                        : std::format("{} {}", track, lane),
     .now = name});
}

auto SOUND::COMMANDS::bussed(Whole track, Flag on) -> Flag {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (track >= tracks.size() || tracks[track].bus == on) return false;
  return kept(
    {.word = HISTORY::WORD::BUS,
     .at = std::format("{}", track),
     .now = on ? HISTORY::WORD::ON : HISTORY::WORD::OFF});
}

auto SOUND::COMMANDS::quieted(const String &node, Flag on) -> Flag {
  if (TRANSPORT::acting()) return QUIET::act(node, on);
  QUIET::forget(node);
  return kept(
    {.word = HISTORY::WORD::QUIET,
     .at = node,
     .now = on ? HISTORY::WORD::ON : HISTORY::WORD::OFF});
}
