// SPDX-License-Identifier: AGPL-3.0-or-later
#include <ranges>
#include <utility>

#include "graph.acted.hpp"

namespace {
using namespace SOUND;

struct Change {
  Wire wire;
  Flag added = false;
  Vector<Wire> shed;
};

Vector<Change> changes;

auto hanging(const Wire &drawn) -> Vector<Wire> {
  Vector<Wire> held;
  for (const Wire &wire : GRAPH::held().slack)
    if (
      (wire.from == drawn.from && wire.out == drawn.out) ||
      (wire.to == drawn.to && wire.in == drawn.in))
      held.push_back(wire);
  return held;
}

void cut(const Wire &wire) {
  GRAPH::unwire(wire.from, wire.out, wire.to, wire.in);
}

void laid(const Wire &wire) {
  GRAPH::hookup(wire.from, wire.out, wire.to, wire.in);
}

}  // namespace

auto SOUND::GRAPH::ACTED::hookup(
  const String &from, Whole out, const String &to, Whole in) -> Flag {
  const Wire wire = {from, out, to, in};
  Vector<Wire> shed = ::hanging(wire);
  if (!GRAPH::hookup(from, out, to, in)) return false;
  ::changes.push_back({wire, true, std::move(shed)});
  return true;
}

auto SOUND::GRAPH::ACTED::unwire(
  const String &from, Whole out, const String &to, Whole in) -> Flag {
  if (!GRAPH::unwire(from, out, to, in)) return false;
  ::changes.push_back({{from, out, to, in}, false, {}});
  return true;
}

auto SOUND::GRAPH::ACTED::held() -> Whole { return ::changes.size(); }

void SOUND::GRAPH::ACTED::restore() {
  for (const Change &change : ::changes | std::views::reverse) {
    (change.added ? ::cut : ::laid)(change.wire);
    for (const Wire &wire : change.shed) relax(wire);
  }
  ::changes.clear();
}

void SOUND::GRAPH::ACTED::forget() { ::changes.clear(); }
