// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../kind.hpp"
#include "graph.door.wired.hpp"

namespace {
using namespace SOUND;
namespace WIRED = SOUND::VIEWS::WIRED;

auto on(const String &root, const String &node) -> Flag {
  return node == root || GRAPH::claimed(node) == root;
}

auto last(const String &root, const String &plug, Whole kind) -> String {
  const auto inside = [&root](const Wire &wire) { return ::on(root, wire.to); };
  String found;
  for (const Node &node : GRAPH::held().nodes) {
    const Whole out = WIRED::first(node.outs, kind);
    if (out == NONE || node.name == plug || !::on(root, node.name)) continue;
    if (std::ranges::none_of(WIRED::fed(node.name, out, plug), inside))
      found = node.name;
  }
  return found;
}

auto step(const String &root, const Wire &wire, Whole kind) -> Flag {
  return ::on(root, wire.to) &&
         WIRED::first(WIRED::held(wire.to).outs, kind) != NONE;
}

auto walked(const String &root, const String &plug, Whole kind, Whole out)
  -> String {
  String node = root;
  const Whole bound = GRAPH::held().nodes.size();
  for (Whole steps = 0; steps < bound; ++steps) {
    const Vector<Wire> wires = WIRED::fed(node, out, plug);
    const auto next = std::ranges::find_if(
      wires, [&](const Wire &wire) { return ::step(root, wire, kind); });
    if (next == wires.end()) break;
    node = next->to;
    out = WIRED::first(WIRED::held(node).outs, kind);
  }
  return node;
}

}  // namespace

auto SOUND::VIEWS::WIRED::first(const Vector<Port> &ports, Whole kind)
  -> Whole {
  for (Whole port = 0; port < ports.size(); ++port)
    if (ports[port].kind == kind) return port;
  return NONE;
}

auto SOUND::VIEWS::WIRED::held(const String &node) -> const Node & {
  return GRAPH::held().nodes[GRAPH::at(node)];
}

auto SOUND::VIEWS::WIRED::fed(const String &from, Whole out, const String &plug)
  -> Vector<Wire> {
  Vector<Wire> wires;
  for (const Wire &wire : GRAPH::held().wires)
    if (wire.from == from && wire.out == out && wire.to != plug)
      wires.push_back(wire);
  return wires;
}

auto SOUND::VIEWS::WIRED::end(const String &plug, Whole kind, Whole out)
  -> String {
  const String root = steering();
  if (root.empty()) return {};
  if (!KIND::channelled(kind) || out == NONE) return ::last(root, plug, kind);
  return ::walked(root, plug, kind, out);
}
