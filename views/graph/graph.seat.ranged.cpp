// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../views.kinds.hpp"
#include "graph.seat.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::VIEWS::WIRED::SEAT;
using VIEWS::WIRED::CELL;
using VIEWS::WIRED::WIDE;

constexpr Float GAP = 3.0f;
constexpr Float SPARE = 1.0f;
constexpr Float EAST = WIDE - HALF;
constexpr Float WEST = (WIDE + AIR) / HALVED;

auto asked(const String &name, Float letter) -> Float {
  const Float columns = Float(UNICODE::columns(name));
  return columns * VIEWS::LETTERS::ADVANCE * letter + ::SPARE;
}

auto east(const Node &node, Whole out) -> Float {
  return GRAPH::admitted(node.name, out) == NONE ? ::EAST : ::EAST - KNOB;
}

auto reach(const Node &node) -> Float {
  Float reach = 0.0f;
  for (const Port &in : node.ins)
    reach = std::max(
      reach, ::asked(VIEWS::KINDS::called(in.name, in.kind), LETTER) + ::GAP);
  return std::min(CELL + reach, ::WEST);
}

}  // namespace

void SOUND::VIEWS::WIRED::ranged(
  const Node &node, const String &box, const Vector<String> &names,
  Float letter) {
  Float west = ::WEST;
  for (Whole out = 0; out < names.size(); ++out)
    west = std::min(west, ::east(node, out) - ::asked(names[out], letter));
  west = std::max(west, ::reach(node));
  const GUI::Handle page = VIEWS::document();
  for (Whole out = 0; out < names.size(); ++out) {
    const String id = socket(box, OUT, out) + "." + SEAT::LABELLED;
    const Float down = GUI::GET::position(page, id.c_str()).y;
    GUI::set(page, id.c_str(), GUI::Position{west, down});
    GUI::set(page, id.c_str(), GUI::Extent{::east(node, out) - west, CELL});
  }
}
