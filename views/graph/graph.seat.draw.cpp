// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/seat.hpp>

#include "../../graph.hpp"
#include "graph.seat.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::VIEWS::WIRED::SEAT;

Map<GUI::Handle, Whole> shown, drawn, stirred;
Map<GUI::Handle, String> pictured;
Map<GUI::Handle, Whole> born;
Map<GUI::Handle, Vector<Vector<GRAPH::Hearing>>> heard;
Map<GUI::Handle, VIEWS::ATTENTION::Mark> marks;

auto hearings() -> Vector<Vector<GRAPH::Hearing>> {
  return GRAPH::heard(GRAPH::held().nodes, GRAPH::held().wires);
}

auto reseated(GUI::Handle page, Flag again, const String &track) -> Flag {
  return again || GRAPH::held().nodes.size() != ::shown[page] ||
         GRAPH::held().wires.size() != ::drawn[page] ||
         track != ::pictured[page] || GRAPH::counted() != ::stirred[page] ||
         ::hearings() != ::heard[page] ||
         VIEWS::WIRED::marked() != ::marks[page];
}

void keep(GUI::Handle page, const String &track) {
  ::shown[page] = GRAPH::held().nodes.size();
  ::drawn[page] = GRAPH::held().wires.size();
  ::pictured[page] = track;
  ::stirred[page] = GRAPH::counted();
  ::heard[page] = ::hearings();
  ::marks[page] = VIEWS::WIRED::marked();
}

void wear(GUI::Handle page, const Vector<VIEWS::WIRED::Seen> &seen) {
  const String board = VIEWS::WIRED::board();
  const GUI::Extent view = GUI::GET::measured(page, board.c_str());
  for (Whole index = 0; index < seen.size(); ++index) {
    if (!seen[index].stands) continue;
    const String id = GUI::SAC::SEAT::named(board.c_str(), index);
    GUI::set(page, id.c_str(), VIEWS::WIRED::placed(index, seen, view));
    titled(index, id);
    worn(index, id);
    barred(index, id);
    knobbed(index, id);
    VIEWS::WIRED::filled(GRAPH::held().nodes[index], id);
    VIEWS::WIRED::laned(index, id);
  }
}

}  // namespace

auto SOUND::VIEWS::WIRED::deep(const Node &node) -> Float {
  const Whole rows = std::max(node.ins.size(), node.outs.size()) + 1 +
                     (surfaced(node) ? SEAT::DEVISED : 0);
  return std::max(SEAT::TALL, CELL * Float(rows));
}

void SOUND::VIEWS::WIRED::draw() {
  const GUI::Handle page = document();
  browse();
  door();
  doors();
  menu();
  acts();
  const Flag again = hands();
  const Vector<Seen> seen = picture();
  const String track = steering();
  const Flag renewed = VIEWS::reborn(::born[page]);
  const Flag moved = ::reseated(page, again, track);
  if (moved || renewed)
    SEAT::build(GRAPH::held().nodes.size(), seen, ::shown[page]);
  ::keep(page, track);
  ::wear(page, seen);
  bound();
  follow(moved);
  grid();
  aim();
}
