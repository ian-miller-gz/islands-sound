// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../kind.hpp"
#include "graph.inputs.hpp"

namespace {
using namespace SOUND;

auto heard(const Node &node) -> Flag {
  return node.seat == Node::PLUGIN && !node.device.empty() &&
         node.ins.empty() && !node.outs.empty() &&
         node.outs[0].kind == KIND::NOTES;
}

auto landed(const Wire &wire, Whole kind) -> Whole {
  if (GRAPH::dormant(wire) || !GRAPH::rooted(wire.to)) return NONE;
  const Vector<Port> &ins = GRAPH::held().nodes[GRAPH::at(wire.to)].ins;
  if (wire.in >= ins.size() || ins[wire.in].kind != kind) return NONE;
  return ins[wire.in].lane;
}

auto plugged(const Wire &wire) -> Flag {
  const Whole sink = GRAPH::at(wire.to);
  return !GRAPH::dormant(wire) && sink != NONE &&
         GRAPH::held().nodes[sink].seat == Node::PLUGIN;
}

}  // namespace

auto SOUND::GRAPH::inputs() -> Vector<String> {
  Vector<String> names;
  for (const Node &node : held().nodes)
    if (::heard(node)) names.push_back(node.name);
  return names;
}

auto SOUND::GRAPH::inputs(const String &root, Whole kind) -> Vector<String> {
  Vector<String> names;
  for (const String &node : inputs())
    if (std::ranges::any_of(reaches(node, kind), [&](const Reach &one) {
          return one.root == root;
        }))
      names.push_back(node);
  return names;
}

auto SOUND::GRAPH::reaches(const String &node, Whole kind) -> Vector<Reach> {
  Vector<Reach> reached;
  const Whole stood = at(node);
  if (stood == NONE || !::heard(held().nodes[stood])) return reached;
  const Vector<Port> &outs = held().nodes[stood].outs;
  for (const Wire &wire : held().wires) {
    if (wire.from != node || wire.out >= outs.size()) continue;
    if (outs[wire.out].kind != kind) continue;
    const Whole lane = ::landed(wire, kind);
    if (lane != NONE) reached.push_back({wire.to, lane});
  }
  return reached;
}

auto SOUND::GRAPH::sinks(const String &node, Whole kind) -> Vector<String> {
  Vector<String> fed;
  const Whole stood = at(node);
  if (stood == NONE || !::heard(held().nodes[stood])) return fed;
  const Vector<Port> &outs = held().nodes[stood].outs;
  for (const Wire &wire : held().wires)
    if (
      wire.from == node && wire.out < outs.size() &&
      outs[wire.out].kind == kind && ::plugged(wire))
      fed.push_back(wire.to);
  return fed;
}

auto SOUND::GRAPH::sources(const String &node, Whole kind) -> Vector<String> {
  Vector<String> names;
  for (const String &input : inputs())
    if (std::ranges::contains(sinks(input, kind), node)) names.push_back(input);
  return names;
}

auto SOUND::GRAPH::device(const String &node) -> String {
  const Whole stood = at(node);
  return stood == NONE ? String() : held().nodes[stood].device;
}
