// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdlib>

#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>

#include "../../graph.hpp"
#include "../views.wired.hpp"
#include "graph.internal.hpp"

namespace {
using namespace SOUND;

constexpr Integer BASE = 10;

struct End {
  Whole node = NONE, port = NONE;
};

auto ended(const String &id, STRING::Hot side) -> End {
  const Whole row = GUI::SAC::SEAT::row(id, VIEWS::WIRED::board().c_str());
  const auto dot = id.rfind('.');
  if (row >= GRAPH::held().nodes.size() || dot == String::npos) return {};
  const String tail = id.substr(dot + 1), faced(side);
  if (!tail.starts_with(faced)) return {};
  return {
    row, Whole(std::strtoul(tail.c_str() + faced.size(), nullptr, ::BASE))};
}

}  // namespace

auto SOUND::VIEWS::WIRED::GET::cables(GUI::Handle page) -> Vector<Cable> {
  Vector<Cable> held;
  for (const GUI::NGA::Link &link : GUI::NGA::GET::links(page, "")) {
    const ::End from = ::ended(String(link.from), OUT);
    const ::End to = ::ended(String(link.to), IN);
    if (from.node == NONE || to.node == NONE) continue;
    if (GRAPH::held().nodes[from.node].seat != Node::ROOT) continue;
    held.push_back(
      {from.port, to.port, GRAPH::held().nodes[to.node].name,
       String(link.style), String(link.label)});
  }
  return held;
}
