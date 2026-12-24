// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/nga.hpp>

#include "graph.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::WIRED::CELL;
using VIEWS::WIRED::deep;
using VIEWS::WIRED::Seen;
using VIEWS::WIRED::WIDE;

using VIEWS::WIRED::SPAN;
const CONSTANTS::Constant DROP{
  "graph.row", "Device row height", 90.0f, 40.0f, 240.0f};
constexpr Whole ACROSS = 3;
constexpr Float ORIGIN = 0.0f;
constexpr Float HALVED = 2.0f;

Vector<String> landing;

auto before(Whole index, const Vector<Seen> &seen) -> Whole {
  for (Whole step = index; step > 0; --step)
    if (seen[step - 1].stands) return step - 1;
  return NONE;
}

auto stacked(const Berth &held, const Node &prior) -> GUI::Position {
  return {held.across, held.down + ::deep(prior) + ::CELL};
}

auto fed(const String &node, const String &page) -> Berth {
  for (const Wire &wire : GRAPH::held().wires) {
    if (wire.to != node || wire.from == node) continue;
    const Berth from = GRAPH::berth(wire.from, page);
    if (from.across != Float(NONE) && from.down != Float(NONE)) return from;
  }
  return {};
}

auto started(Whole index, const Vector<Seen> &seen, const String &page,
             const GUI::Position &middle) -> GUI::Position {
  const Vector<Node> &nodes = GRAPH::held().nodes;
  const Flag landed = std::ranges::contains(::landing, nodes[index].name);
  const Berth source = landed ? ::fed(nodes[index].name, page) : Berth{};
  if (source.across != Float(NONE))
    return {source.across + ::SPAN, source.down};
  const Whole prior = ::before(index, seen);
  if (prior == NONE) return middle;
  return ::stacked(GRAPH::berth(nodes[prior].name, page), nodes[prior]);
}

auto derived(
  Whole index, const Vector<Seen> &seen, const GUI::Extent &view,
  const String &page) -> GUI::Position {
  const GUI::Handle document = VIEWS::document();
  const String board = VIEWS::WIRED::board();
  const Float scale = GUI::NGA::GET::zoom(document, board.c_str()).value;
  if (view.w <= ::ORIGIN || view.h <= ::ORIGIN || scale <= ::ORIGIN)
    return {
      ::CELL + Float(index % ::ACROSS) * ::SPAN,
      ::CELL + Float(index / ::ACROSS) * ::DROP};
  const GUI::NGA::Pan pan = GUI::NGA::GET::pan(document, board.c_str());
  const Float foot = pan.y + view.h / scale;
  const GUI::Position middle = {
    pan.x + view.w / scale / ::HALVED, (pan.y + foot) / ::HALVED};
  const GUI::Position at = ::started(index, seen, page, middle);
  const GUI::Position clear = VIEWS::WIRED::cleared(
    at, ::deep(GRAPH::held().nodes[index]), seen, page, pan.y, foot);
  return {std::max(::ORIGIN, clear.x), std::max(::ORIGIN, clear.y)};
}

}  // namespace

void SOUND::VIEWS::WIRED::land(const String &node) {
  if (!std::ranges::contains(::landing, node)) ::landing.push_back(node);
}

auto SOUND::VIEWS::WIRED::placed(
  Whole index, const Vector<Seen> &seen,
  const GUI::Extent &view) -> GUI::Position {
  const Node &node = GRAPH::held().nodes[index];
  const String page = VIEWS::WIRED::steering();
  const Berth held = GRAPH::berth(node.name, page);
  if (held.across != Float(NONE) && held.down != Float(NONE))
    return {held.across, held.down};
  const GUI::Position at = ::derived(index, seen, view, page);
  GRAPH::home(node.name, page, at.x, at.y);
  return at;
}
