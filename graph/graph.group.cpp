// SPDX-License-Identifier: AGPL-3.0-or-later
#include "graph.group.hpp"
#include "graph.internal.hpp"

auto SOUND::GRAPH::answers(const Node &node) -> Flag {
  if (node.seat != Node::PLUGIN) return false;
  for (const Port &in : node.ins)
    if (KIND::channelled(in.kind)) return true;
  return false;
}

auto SOUND::GRAPH::group(const String &node, Whole channel) -> Flag {
  const Whole stood = at(node);
  if (stood == NONE || !answers(held().nodes[stood])) return false;
  if (channel != NONE && channel >= KIND::CHANNELS) return false;
  standing().nodes[stood].channel = channel;
  stir();
  return true;
}

auto SOUND::GRAPH::GET::group(const String &node) -> Whole {
  const Whole stood = at(node);
  return stood == NONE ? NONE : held().nodes[stood].channel;
}
