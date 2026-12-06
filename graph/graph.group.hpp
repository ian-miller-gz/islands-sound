// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "graph.model.hpp"

namespace SOUND::GRAPH {

struct Hearing {
  Whole root = NONE, out = NONE;
  auto operator==(const Hearing &) const -> Flag = default;
};

auto answers(const Node &node) -> Flag;

auto group(const String &node, Whole channel) -> Flag;

auto heard(const Vector<Node> &nodes, const Vector<Wire> &wires)
  -> Vector<Vector<Hearing>>;

namespace GET {

auto group(const String &node) -> Whole;

}  // namespace GET

}  // namespace SOUND::GRAPH
