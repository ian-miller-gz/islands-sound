// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../graph.hpp"
#include "../inventory.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "commands.fire.hpp"

namespace {
using namespace SOUND;
using TRANSPORT::Marker;

struct Read {
  Whole from = 0, to = 0;
};

struct Window {
  Whole last = 0, locates = NONE;
  Flag open = false;
};

Window window;

auto stopped(const Marker &marker) -> Flag { return !marker.playing; }
auto begun(const Marker &) -> Flag { return !::window.open; }
auto landed(const Marker &marker) -> Flag {
  return marker.locates != ::window.locates;
}
auto wrapped(const Marker &marker) -> Flag {
  return marker.position < ::window.last;
}
auto playing(const Marker &) -> Flag { return true; }

auto none(const Marker &) -> Vector<Read> { return {}; }
auto onward(const Marker &marker) -> Vector<Read> {
  return {{::window.last, marker.position}};
}
auto cycled(const Marker &marker) -> Vector<Read> {
  const Span cycle = TRANSPORT::cycled(::window.last);
  return {{::window.last, cycle.to}, {cycle.from, marker.position}};
}

struct Case {
  auto (*meets)(const Marker &marker) -> Flag;
  auto (*reads)(const Marker &marker) -> Vector<Read>;
};

constexpr Case CASES[] = {
  {::stopped, ::none},
  {::begun, ::onward},
  {::landed, ::none},
  {::wrapped, ::cycled},
  {::playing, ::onward}};

auto fetched(const Marker &marker) -> Vector<Read> {
  for (const Case &row : ::CASES)
    if (row.meets(marker)) return row.reads(marker);
  return {};
}

void sent(const String &node, Whole out, const Event &event, Whole depth) {
  if (depth == 0) return;
  Vector<Wire> leaving;
  for (const Wire &wire : GRAPH::held().wires)
    if (wire.from == node && wire.out == out) leaving.push_back(wire);
  for (const Wire &wire : leaving)
    for (const COMMANDS::Sent &next :
         COMMANDS::deliver(wire.to, wire.in, event))
      ::sent(wire.to, next.out, next.event, depth - 1);
}

void fired(const TIMELINE::Crossed &crossed) {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (crossed.track >= tracks.size()) return;
  const String root = tracks[crossed.track].root;
  if (root.empty()) return;
  ::sent(root, crossed.lane, crossed.event, GRAPH::held().nodes.size());
}

}  // namespace

void SOUND::COMMANDS::fire() {
  RUNS::sweep();
  GATED::sweep();
  const Marker marker = TRANSPORT::marker();
  if (marker.playing && !::window.open) GATED::forget();
  const Vector<Read> reads = ::fetched(marker);
  ::window = {marker.position, marker.locates, marker.playing};
  for (const Read &span : reads)
    for (const TIMELINE::Crossed &crossed :
         TIMELINE::crossed(INVENTORY::held(), span.from, span.to))
      ::fired(crossed);
}
