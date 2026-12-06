// SPDX-License-Identifier: AGPL-3.0-or-later
#include "graph.destinations.hpp"
#include "graph.group.hpp"
#include "graph.internal.hpp"

namespace {
using namespace SOUND;

auto found(const Vector<Node> &nodes, const String &name) -> Whole {
  for (Whole node = 0; node < nodes.size(); ++node)
    if (nodes[node].seat == Node::ROOT && nodes[node].name == name) return node;
  return NONE;
}

auto taken(const Node &node, Whole kind) -> Flag {
  for (const Port &in : node.ins)
    if (in.kind == kind) return true;
  return false;
}

auto joined(
  const Vector<Wire> &wires, const String &root, Whole out,
  const String &node) -> Flag {
  for (const Wire &wire : wires)
    if (wire.from == root && wire.out == out && wire.to == node) return true;
  return false;
}

auto hears(
  const Vector<Node> &nodes, const Vector<Wire> &wires, Whole at,
  Whole out) -> Flag {
  const Node &node = nodes[at];
  const Whole root = ::found(nodes, node.claim);
  if (!GRAPH::answers(node) || node.channel == NONE || root == NONE)
    return false;
  const Vector<Port> &outs = nodes[root].outs;
  return out < outs.size() && outs[out].channel == node.channel &&
         ::taken(node, outs[out].kind) &&
         !::joined(wires, nodes[root].name, out, node.name);
}

auto lanes(const Vector<Node> &nodes, const Vector<Wire> &wires, Whole at)
  -> Vector<GRAPH::Hearing> {
  Vector<GRAPH::Hearing> heard;
  const Whole root = ::found(nodes, nodes[at].claim);
  if (root == NONE) return heard;
  for (Whole out = 0; out < nodes[root].outs.size(); ++out)
    if (::hears(nodes, wires, at, out)) heard.push_back({root, out});
  return heard;
}

}  // namespace

auto SOUND::GRAPH::heard(const Vector<Node> &nodes, const Vector<Wire> &wires)
  -> Vector<Vector<Hearing>> {
  Vector<Vector<Hearing>> hearings(nodes.size());
  for (Whole node = 0; node < nodes.size(); ++node)
    hearings[node] = ::lanes(nodes, wires, node);
  return hearings;
}

auto SOUND::GRAPH::hears(const String &node, const String &root, Whole out)
  -> Flag {
  const Whole stood = at(node);
  if (stood == NONE || held().nodes[stood].claim != root) return false;
  return ::hears(held().nodes, held().wires, stood, out);
}
