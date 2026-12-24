// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../commands.hpp"
#include "../graph.hpp"
#include "../kind.hpp"

namespace {
using namespace SOUND;
using MASTER::Source;

auto claimed(const Node &node, const String &root) -> Flag {
  return node.name == root || node.claim == root;
}

void noted(Vector<Source> &sources, const Node &node, Whole out) {
  const Flag rooted = node.seat == Node::ROOT;
  const Source source = {
    node.name, rooted ? out : NONE, rooted ? node.name : node.claim};
  const auto same = [&](const Source &held) {
    return held.node == source.node && held.out == source.out;
  };
  if (std::none_of(sources.begin(), sources.end(), same))
    sources.push_back(source);
}

void whole(Vector<Source> &sources, const String &root) {
  const Whole stood = GRAPH::at(root);
  if (stood == NONE) return;
  const Node &node = GRAPH::held().nodes[stood];
  for (Whole out = 0; out < node.outs.size(); ++out)
    if (node.outs[out].kind == KIND::AUDIO)
      sources.push_back({root, out, root});
}

}  // namespace

auto SOUND::COMMANDS::leaving(const String &root) -> Vector<MASTER::Source> {
  const Graph &graph = GRAPH::held();
  if (const String clock = GRAPH::clock(); GRAPH::claimed(clock) == root)
    return {{.node = clock}};
  Vector<Source> sources;
  for (const Wire &wire : graph.wires) {
    const Whole from = GRAPH::at(wire.from), to = GRAPH::at(wire.to);
    if (from == NONE || to == NONE) continue;
    const Node &source = graph.nodes[from];
    if (!::claimed(source, root) || ::claimed(graph.nodes[to], root)) continue;
    if (
      wire.out >= source.outs.size() ||
      source.outs[wire.out].kind != KIND::AUDIO)
      continue;
    ::noted(sources, source, wire.out);
  }
  if (sources.empty()) ::whole(sources, root);
  return sources;
}
