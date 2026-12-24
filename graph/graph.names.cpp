// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "graph.internal.hpp"

namespace {
using namespace SOUND;

auto worn(const String &name) -> Flag { return GRAPH::at(name) != NONE; }

template <typename Row>
void moved(Vector<Row> &row, Whole from, Whole place) {
  const auto first = row.begin();
  const auto at = [&](Whole n) { return first + static_cast<Integer>(n); };
  if (place < from)
    std::rotate(at(place), at(from), at(from + 1));
  else
    std::rotate(at(from), at(from + 1), at(place + 1));
}

}  // namespace

auto SOUND::GRAPH::at(const String &name) -> Whole {
  if (name.empty()) return NONE;
  const Vector<Node> &nodes = held().nodes;
  for (Whole node = 0; node < nodes.size(); ++node)
    if (nodes[node].name == name) return node;
  return NONE;
}

auto SOUND::GRAPH::stamped(const String &word) -> String {
  if (!::worn(word)) return word;
  for (Whole count = 2;; ++count) {
    const String said = std::format("{}{}", word, count);
    if (!::worn(said)) return said;
  }
}

void SOUND::GRAPH::shift(const Wire &wire, Whole place) {
  Vector<Wire> &wires = standing().wires;
  const auto stood = std::ranges::find(wires, wire);
  const Whole from = Whole(stood - wires.begin());
  if (stood == wires.end() || place >= wires.size() || place == from) return;
  ::moved(wires, from, place);
  stir();
}

void SOUND::GRAPH::shift(const String &name, Whole place) {
  const Whole from = at(name);
  if (from == NONE || place >= stands().size() || place == from) return;
  ::moved(standing().nodes, from, place);
  ::moved(stands(), from, place);
  stir();
}
