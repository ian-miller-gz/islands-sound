// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../stage.hpp"
#include "graph.intake.hpp"
#include "graph.internal.hpp"

namespace {
using namespace SOUND;

Whole numbered = 0;

auto strands() -> Vector<Vector<Wire> *> {
  return {&GRAPH::standing().wires, &GRAPH::standing().slack};
}

void shifted(const String &root, Whole out) {
  for (Vector<Wire> *wires : ::strands())
    for (Wire &wire : *wires)
      if (wire.from == root && wire.out >= out) ++wire.out;
  for (Port &port : GRAPH::standing().nodes[GRAPH::at(root)].ins)
    if (port.lane != NONE && port.lane >= out) ++port.lane;
}

void mirrored(const String &root, const Port &port, Whole out) {
  const String taking = GRAPH::recorder(root);
  if (taking.empty()) return;
  for (Vector<Wire> *wires : ::strands())
    for (Wire &wire : *wires)
      if (wire.to == taking && wire.in >= out) ++wire.in;
  Vector<Port> &ins = GRAPH::standing().nodes[GRAPH::at(taking)].ins;
  if (out > ins.size()) return;
  ins.insert(ins.begin() + static_cast<Integer>(out), GRAPH::mirrored(port));
}

}  // namespace

auto SOUND::GRAPH::grow(const String &root, const Port &port, Whole out)
  -> Whole {
  if (!rooted(root)) return NONE;
  const Whole stood = at(root);
  Vector<Port> &outs = standing().nodes[stood].outs;
  if (out > outs.size()) return NONE;
  ::shifted(root, out);
  ::mirrored(root, port, out);
  outs.insert(outs.begin() + static_cast<Integer>(out), port);
  if (port.number == NONE) outs[out].number = ::numbered++;
  Stand &fresh = renew(stood);
  INTAKE::shifted(fresh, out, false);
  for (Tape &tape : fresh.tapes)
    tape.runs.emplace(tape.runs.begin() + static_cast<Integer>(out));
  stir();
  return out;
}

auto SOUND::GRAPH::grow(const String &root, Whole kind) -> Whole {
  if (!rooted(root)) return NONE;
  const Whole node = at(root);
  Vector<Port> &outs = standing().nodes[node].outs;
  outs.push_back(
    {.kind = kind, .name = KIND::spoken(kind), .number = ::numbered++});
  for (Tape &tape : renew(node).tapes) tape.runs.push_back({});
  const String taking = recorder(root);
  if (!taking.empty())
    standing().nodes[at(taking)].ins.push_back(mirrored(outs.back()));
  PLAN::owe();
  return outs.size() - 1;
}

auto SOUND::GRAPH::root(const Vector<Whole> &kinds) -> String {
  return root(kinds, "root");
}

auto SOUND::GRAPH::root(const Vector<Whole> &kinds, const String &name)
  -> String {
  const PLUGIN::Offer &stage = STAGE::offer();
  const String node = added(
    {.seat = Node::ROOT, .name = stamped(name)},
    {.offer = &stage, .instance = stage.surface->create(RATE, CHANNELS)});
  for (Whole kind : kinds) grow(node, kind);
  return node;
}
