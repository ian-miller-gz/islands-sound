// SPDX-License-Identifier: AGPL-3.0-or-later
#include "graph.plan.hpp"

namespace {
using namespace SOUND;

auto same(const Wire &one, const Wire &other) -> Flag {
  return one.from == other.from && one.out == other.out && one.to == other.to &&
         one.in == other.in;
}

auto kept(const Wire &wire, const Vector<Wire> &after) -> Flag {
  for (const Wire &other : after)
    if (::same(wire, other)) return true;
  return false;
}

auto found(const String &name, const GRAPH::Plan &plan) -> Whole {
  for (Whole node = 0; node < plan.nodes.size(); ++node)
    if (plan.nodes[node].name == name) return node;
  return NONE;
}

auto numbered(const Node &root, Whole lane) -> Whole {
  return lane < root.outs.size() ? root.outs[lane].number : NONE;
}

auto entered(const Node &sink, Whole in) -> Whole {
  if (sink.seat == Node::PLUGIN) return in;
  if (sink.seat == Node::RECORD || in >= sink.ins.size()) return NONE;
  return ::numbered(sink, sink.ins[in].lane);
}

auto placeless(const GRAPH::Plan &plan) -> Vector<Wire> {
  Vector<Wire> wires = plan.wires;
  for (Whole wire = 0; wire < wires.size(); ++wire) {
    const Whole from = plan.sources[wire];
    if (from == NONE) continue;
    const Node &source = plan.nodes[from];
    if (source.seat == Node::ROOT)
      wires[wire].out = ::numbered(source, wires[wire].out);
    else if (source.quiet)
      wires[wire].from.clear();
  }
  for (Whole node = 0; node < plan.feeds.size(); ++node)
    for (const Whole wire : plan.feeds[node])
      wires[wire].in = ::entered(plan.nodes[node], wires[wire].in);
  return wires;
}

auto noted(const GRAPH::Plan &plan, Whole wire) -> Flag {
  const Whole from = plan.sources[wire];
  if (from >= plan.nodes.size()) return false;
  const Vector<Port> &outs = plan.nodes[from].outs;
  const Whole out = plan.wires[wire].out;
  return out < outs.size() &&
         KIND::carries(outs[out].kind, AUDIO::PLUGIN::Event::NOTE_ON);
}

auto cut(const Wire &wire, const Node &source, const Node &sink) -> GRAPH::Cut {
  GRAPH::Cut cut;
  if (source.seat == Node::ROOT) cut = {wire.from, wire.out};
  for (Whole lane = 0; lane < sink.outs.size(); ++lane)
    if (sink.seat == Node::ROOT && sink.outs[lane].number == wire.in)
      cut.lane = lane;
  return cut;
}

}  // namespace

void SOUND::GRAPH::cuts(const Plan &before, Plan &after) {
  after.cuts.assign(after.nodes.size(), {});
  const Vector<Wire> stood = ::placeless(before), standing = ::placeless(after);
  for (Whole wire = 0; wire < stood.size(); ++wire) {
    if (!::noted(before, wire) || ::kept(stood[wire], standing)) continue;
    const Whole sink = ::found(stood[wire].to, after);
    if (sink == NONE) continue;
    const Cut cut =
      ::cut(stood[wire], before.nodes[before.sources[wire]], after.nodes[sink]);
    if (!cut.root.empty() || cut.lane != NONE) after.cuts[sink].push_back(cut);
  }
}
