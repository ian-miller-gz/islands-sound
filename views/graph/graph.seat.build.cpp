// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/seat.hpp>

#include "../../boards.hpp"
#include "../../graph.hpp"
#include "graph.seat.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::VIEWS::WIRED::SEAT;

void hung(
  GUI::Handle page, const String &board, Whole row, const String &node,
  Side side, Whole port) {
  if (GRAPH::joined(node, side, port) > 0) return;
  const String id = VIEWS::WIRED::socket(
    GUI::SAC::SEAT::named(board.c_str(), row),
    side == Side::OUT ? VIEWS::WIRED::OUT : VIEWS::WIRED::IN, port);
  GUI::set(page, id.c_str(), GUI::Text{SLACK});
}

auto standing(const Wire &wire, const Vector<VIEWS::WIRED::Seen> &seen)
  -> Flag {
  const Whole source = GRAPH::at(wire.from), sink = GRAPH::at(wire.to);
  return source != NONE && sink != NONE && seen[source].stands &&
         seen[sink].stands;
}

void join(GUI::Handle page, const String &board, const Wire &wire) {
  const String from = VIEWS::WIRED::socket(
    GUI::SAC::SEAT::named(board.c_str(), GRAPH::at(wire.from)),
    VIEWS::WIRED::OUT, wire.out);
  const String to = VIEWS::WIRED::socket(
    GUI::SAC::SEAT::named(board.c_str(), GRAPH::at(wire.to)), VIEWS::WIRED::IN,
    wire.in);
  GUI::NGA::connect(
    page, from.c_str(), to.c_str(),
    GRAPH::dormant(wire) ? GUI::Style{DORMANT} : GUI::Style{});
  GUI::set(page, from.c_str(), GUI::Text{LANDED});
  GUI::set(page, to.c_str(), GUI::Text{LANDED});
}

}  // namespace

void SOUND::VIEWS::WIRED::SEAT::build(
  Whole nodes, const Vector<Seen> &seen, Whole before) {
  const GUI::Handle page = VIEWS::document();
  const String board = WIRED::board();
  BOARDS::sweep(page, board.c_str(), 0, std::max(before, nodes));
  for (Whole index = 0; index < nodes; ++index)
    if (seen[index].stands) box(index);
  for (const Wire &wire : GRAPH::held().wires)
    if (::standing(wire, seen)) ::join(page, board, wire);
  for (const Wire &wire : GRAPH::held().slack) {
    if (!::standing(wire, seen)) continue;
    ::hung(page, board, GRAPH::at(wire.from), wire.from, Side::OUT, wire.out);
    ::hung(page, board, GRAPH::at(wire.to), wire.to, Side::IN, wire.in);
  }
  WIRED::cables(page, board);
}
