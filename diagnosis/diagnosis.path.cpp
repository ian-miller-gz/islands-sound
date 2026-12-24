// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../graph.hpp"
#include "diagnosis.internal.hpp"

namespace {
using namespace SOUND;
using DIAGNOSIS::Spot;

auto side(const Node &node, Whole in) -> Flag {
  if (node.seat != Node::PLUGIN || node.ins[in].kind != KIND::AUDIO)
    return false;
  for (Whole before = 0; before < in; ++before)
    if (node.ins[before].kind == KIND::AUDIO) return true;
  return false;
}

auto landed(Whole to, Whole in) -> Spot {
  const Node &sink = DIAGNOSIS::held(to);
  if (sink.seat == Node::RECORD || in >= sink.ins.size()) return {};
  if (::side(sink, in)) return {};
  if (sink.seat == Node::PLUGIN) return {.node = to};
  return sink.ins[in].lane == NONE ? Spot{}
                                   : Spot{.node = to, .out = sink.ins[in].lane};
}

auto heard(const Node &node, Whole out) -> Flag {
  if (out >= node.outs.size()) return false;
  const Whole kind = node.outs[out].kind;
  return kind == KIND::AUDIO || kind == KIND::NOTES;
}

auto listens(const Node &from, Whole out, Whole to) -> Flag {
  const Whole sent = from.outs[out].channel;
  const Whole channel = DIAGNOSIS::held(to).channel;
  return sent == NONE || channel == NONE || sent == channel;
}

void added(Vector<Spot> &spots, const Spot &spot) {
  if (spot.node == NONE) return;
  if (std::ranges::find(spots, spot) == spots.end()) spots.push_back(spot);
}

}  // namespace

auto SOUND::DIAGNOSIS::onward(const Spot &spot) -> Vector<Spot> {
  Vector<Spot> next;
  const Node &node = held(spot.node);
  for (const Wire &wire : GRAPH::held().wires) {
    if (wire.from != node.name || !::heard(node, wire.out)) continue;
    if (spot.out != NONE && wire.out != spot.out) continue;
    const Whole to = GRAPH::at(wire.to);
    if (to != NONE && !GRAPH::dormant(wire) && ::listens(node, wire.out, to))
      ::added(next, ::landed(to, wire.in));
  }
  if (spot.out == NONE || !::heard(node, spot.out)) return next;
  for (const GRAPH::Destination &each :
       GRAPH::destinations(node.name, spot.out))
    if (each.heard) ::added(next, {.node = GRAPH::at(each.node)});
  return next;
}

auto SOUND::DIAGNOSIS::reached(const Spot &start, const Span *span)
  -> Vector<Spot> {
  Vector<Spot> spots = {start};
  for (Whole at = 0; at < spots.size(); ++at) {
    const Spot spot = spots[at];
    if (span != nullptr && *blocked(spot, *span).key != '\0') continue;
    for (const Spot &next : onward(spot)) ::added(spots, next);
  }
  return spots;
}

auto SOUND::DIAGNOSIS::among(const Vector<Spot> &spots, Whole node) -> Flag {
  return std::ranges::find(spots, node, &Spot::node) != spots.end();
}

auto SOUND::DIAGNOSIS::crossed(const Spot &start, Whole goal, const Span &span)
  -> Cause {
  const Vector<Spot> all = reached(start);
  if (!among(all, goal)) return uncabled(all);
  for (const Spot &spot : reached(start, &span)) {
    const Cause cause = blocked(spot, span);
    if (*cause.key == '\0' && spot.node == goal) return {};
  }
  for (const Spot &spot : reached(start, &span))
    if (among(reached(spot), goal))
      if (const Cause cause = blocked(spot, span); *cause.key != '\0')
        return cause;
  return {};
}
