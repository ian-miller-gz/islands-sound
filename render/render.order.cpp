// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "render.internal.hpp"

namespace {
using namespace SOUND;

struct Ends {
  Whole from = NONE, to = NONE;
};

Vector<Ends> joins;
Vector<Flag> taken;
Vector<Whole> owing;
Vector<Whole> walk;
Vector<Vector<GRAPH::Hearing>> hearings;
Whole counted = NONE;
Flag whole = false;

auto live() -> Vector<Wire> {
  Vector<Wire> drawn;
  const Vector<Wire> &wires = GRAPH::held().wires;
  const Vector<Flag> &dormant = GRAPH::dormant();
  for (Whole row = 0; row < wires.size() && row < dormant.size(); ++row)
    if (!dormant[row]) drawn.push_back(wires[row]);
  return drawn;
}

void ends(const Vector<Wire> &wires) {
  joins.clear();
  for (const Wire &wire : wires)
    joins.push_back({GRAPH::at(wire.from), GRAPH::at(wire.to)});
  for (Whole node = 0; node < hearings.size(); ++node)
    for (const GRAPH::Hearing &hearing : hearings[node])
      joins.push_back({hearing.root, node});
}

void owed() {
  owing.assign(taken.size(), 0);
  for (const Ends &wire : joins)
    if (wire.from != NONE && wire.to != NONE && !taken[wire.from])
      ++owing[wire.to];
}

auto ready() -> Whole {
  for (Whole node = 0; node < taken.size(); ++node)
    if (!taken[node] && owing[node] == 0) return node;
  return NONE;
}

auto built(const Vector<Wire> &wires) -> Flag {
  const Whole nodes = GRAPH::held().nodes.size();
  ::ends(wires);
  taken.assign(nodes, false);
  walk.clear();
  while (walk.size() < nodes) {
    ::owed();
    const Whole next = ::ready();
    if (next == NONE) {
      walk.clear();
      return false;
    }
    taken[next] = true;
    walk.push_back(next);
  }
  return true;
}

void fresh() {
  const Vector<Wire> wires = ::live();
  Vector<Vector<GRAPH::Hearing>> heard =
    GRAPH::heard(GRAPH::held().nodes, wires);
  if (::counted == GRAPH::counted() && heard == ::hearings) return;
  ::hearings = std::move(heard);
  ::whole = ::built(wires);
  ::counted = GRAPH::counted();
}

}  // namespace

auto SOUND::RENDER::order() -> const Vector<Whole> & {
  ::fresh();
  return ::walk;
}

auto SOUND::RENDER::ordered() -> Flag {
  ::fresh();
  return ::whole;
}
