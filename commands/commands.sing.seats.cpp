// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../graph.hpp"
#include "../history.hpp"
#include "../kind.hpp"
#include "../timeline.hpp"
#include "commands.sing.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot INSTRUMENT = "subtractive";
constexpr STRING::Hot SEATED = "seat";
constexpr STRING::Hot WIRED = "wire";

auto first(const Vector<Port> &ports, Whole kind) -> Whole {
  for (Whole port = 0; port < ports.size(); ++port)
    if (ports[port].kind == kind) return port;
  return NONE;
}

auto noded(const String &name) -> const Node & {
  return GRAPH::held().nodes[GRAPH::at(name)];
}

auto fed(const String &node, Whole out) -> Vector<Wire> {
  Vector<Wire> wires;
  for (const Wire &wire : GRAPH::held().wires)
    if (wire.from == node && wire.out == out) wires.push_back(wire);
  return wires;
}

void wired(const Wire &wire) {
  if (wire.out == NONE || wire.in == NONE) return;
  if (!GRAPH::hookup(wire.from, wire.out, wire.to, wire.in)) return;
  HISTORY::record({.act = ::WIRED, .graph = {.wires = {wire}}});
}

void voiced(const String &root, Whole lane) {
  const String node = GRAPH::seat(::INSTRUMENT);
  if (node.empty()) return;
  GRAPH::claim(node, root);
  HISTORY::record(
    {.act = ::SEATED, .graph = {.nodes = {::noded(node)}, .wires = {}}});
  ::wired({root, lane, node, ::first(::noded(node).ins, KIND::NOTES)});
  const Whole out = ::first(::noded(node).outs, KIND::AUDIO);
  const Whole sound = ::first(::noded(root).outs, KIND::AUDIO);
  for (const Wire &wire : ::fed(root, sound))
    ::wired({node, out, wire.to, wire.in});
}

auto noted(Whole track) -> Whole {
  const Vector<ARRANGEMENT::TRACK::Lane> &lanes =
    TIMELINE::held().tracks[track].lanes;
  for (Whole lane = 0; lane < lanes.size(); ++lane)
    if (lanes[lane].kind == KIND::NOTES) return lane;
  return COMMANDS::laned(track, KIND::NOTES);
}

}  // namespace

auto SOUND::COMMANDS::SING::played(Whole track, Whole lane) -> Flag {
  const String &root = TIMELINE::held().tracks[track].root;
  return !root.empty() && !::fed(root, lane).empty();
}

auto SOUND::COMMANDS::SING::laned(Whole track) -> Whole {
  const Vector<ARRANGEMENT::TRACK::Lane> lanes =
    TIMELINE::held().tracks[track].lanes;
  const String root = TIMELINE::held().tracks[track].root;
  const Whole made = COMMANDS::laned(track, KIND::NOTES);
  for (Whole lane = 0; made != NONE && lane < lanes.size(); ++lane) {
    if (lanes[lane].kind != KIND::NOTES || !played(track, lane)) continue;
    for (const Wire &wire : ::fed(root, lane))
      ::wired({root, made, wire.to, wire.in});
    break;
  }
  return made;
}

auto SOUND::COMMANDS::SING::tracked(const String &name) -> Seat {
  const Whole track = COMMANDS::track(name, true);
  if (track == NONE) return {};
  const Whole lane = ::noted(track);
  if (lane != NONE) ::voiced(TIMELINE::held().tracks[track].root, lane);
  return {.track = track, .lane = lane};
}
