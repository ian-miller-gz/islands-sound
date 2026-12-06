// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "graph.destinations.hpp"
#include "graph.internal.hpp"

namespace {
using namespace SOUND;

auto takes(const Node &node, Whole kind) -> Flag {
  const Vector<Whole> kinds = GRAPH::takes(node.plugin);
  return std::find(kinds.begin(), kinds.end(), kind) != kinds.end();
}

auto wired(const String &root, Whole out, const String &node) -> Flag {
  for (const Wire &wire : GRAPH::held().wires)
    if (wire.from == root && wire.out == out && wire.to == node) return true;
  return false;
}

}  // namespace

auto SOUND::GRAPH::takers(const String &root, Whole kind) -> Vector<String> {
  Vector<String> names;
  for (const Node &node : held().nodes)
    if (
      node.seat == Node::PLUGIN && node.claim == root && node.name != root &&
      ::takes(node, kind))
      names.push_back(node.name);
  return names;
}

auto SOUND::GRAPH::destinations(const String &root, Whole out)
  -> Vector<Destination> {
  Vector<Destination> reached;
  if (!rooted(root) || out >= held().nodes[at(root)].outs.size())
    return reached;
  const Whole kind = held().nodes[at(root)].outs[out].kind;
  for (const String &node : takers(root, kind)) {
    const Destination each = {
      node, ::wired(root, out, node), hears(node, root, out)};
    if (each.wired || each.heard) reached.push_back(each);
  }
  return reached;
}
