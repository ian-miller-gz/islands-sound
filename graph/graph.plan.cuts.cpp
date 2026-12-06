// SPDX-License-Identifier: AGPL-3.0-or-later
#include "graph.plan.hpp"

namespace {
using namespace SOUND;

auto same(const Wire &one, const Wire &other) -> Flag {
  return one.from == other.from && one.out == other.out && one.to == other.to &&
         one.in == other.in;
}

auto kept(const Wire &wire, const GRAPH::Plan &after) -> Flag {
  for (const Wire &other : after.wires)
    if (::same(wire, other)) return true;
  return false;
}

auto found(const String &name, const GRAPH::Plan &plan) -> Whole {
  for (Whole node = 0; node < plan.nodes.size(); ++node)
    if (plan.nodes[node].name == name) return node;
  return NONE;
}

auto noted(const GRAPH::Plan &plan, Whole wire) -> Flag {
  const Whole from = wire < plan.sources.size() ? plan.sources[wire] : NONE;
  if (from >= plan.nodes.size()) return false;
  const Node &source = plan.nodes[from];
  const Whole out = plan.wires[wire].out;
  return source.seat == Node::ROOT && out < source.outs.size() &&
         KIND::carries(source.outs[out].kind, AUDIO::PLUGIN::Event::NOTE_ON);
}

}  // namespace

void SOUND::GRAPH::cuts(const Plan &before, Plan &after) {
  after.cuts.assign(after.nodes.size(), {});
  for (Whole wire = 0; wire < before.wires.size(); ++wire) {
    const Wire &held = before.wires[wire];
    if (!::noted(before, wire) || ::kept(held, after)) continue;
    const Whole sink = ::found(held.to, after);
    const Port &port = before.nodes[before.sources[wire]].outs[held.out];
    if (sink != NONE)
      after.cuts[sink].push_back({held.from, held.out, port.channel});
  }
}
