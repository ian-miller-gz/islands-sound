// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/seat.hpp>

#include "../../boards.hpp"
#include "../../graph.hpp"
#include "../../text.hpp"
#include "graph.seat.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::VIEWS::WIRED::SEAT;
using VIEWS::WIRED::CELL;
using VIEWS::WIRED::WIDE;

constexpr STRING::Hot QUIETED = "graph.quiet", OPENED = "graph.face";

void knob(const String &box, Whole out, Whole shift) {
  const GUI::Handle page = VIEWS::document();
  const String id = VIEWS::WIRED::knob(box, out);
  const Float down = CELL * Float(1 + shift + out);
  BOARDS::place(
    page, box.c_str(), "button", id, {WIDE - HALF - KNOB, down},
    {KNOB, LETTER});
  GUI::set(page, id.c_str(), GUI::Style{BOARDS::PLATE});
  GUI::set(page, id.c_str(), GUI::Size{SMALL});
  const String hint = id + "." + HINTED;
  GUI::NODES::create(page, id.c_str(), "label", hint.c_str());
  GUI::set(page, hint.c_str(), GUI::Visibility{false});
  GUI::set(page, hint.c_str(), GUI::Text{TEXT::get(HINT)});
}

void dot(const String &box) {
  const GUI::Handle page = VIEWS::document();
  const String id = box + "." + VIEWS::WIRED::QUIET;
  BOARDS::place(
    page, box.c_str(), "button", id, {WIDE - CELL * DOTTED, ORIGIN},
    {CELL, CELL});
  GUI::set(page, id.c_str(), GUI::Style{BOARDS::PLATE});
  GUI::set(page, id.c_str(), GUI::Size{LETTER});
  VIEWS::TOOLTIPS::note(page, id, ::QUIETED);
}

void face(const String &box) {
  const GUI::Handle page = VIEWS::document();
  const String id = box + "." + VIEWS::WIRED::FACE;
  BOARDS::place(
    page, box.c_str(), "button", id, {WIDE - CELL * FACED, ORIGIN},
    {CELL, CELL});
  GUI::set(page, id.c_str(), GUI::Style{BOARDS::PLATE});
  GUI::set(page, id.c_str(), GUI::Size{LETTER});
  GUI::set(page, id.c_str(), GUI::Text{OPENS});
  VIEWS::TOOLTIPS::note(page, id, ::OPENED);
}

void ports(const String &id, const Node &node, Whole shift) {
  const String steered = VIEWS::WIRED::steering();
  const Flag rooted = node.seat == Node::ROOT;
  const Flag foreign = rooted && !steered.empty() && node.name != steered;
  for (Whole port = 0; port < node.ins.size(); ++port)
    block(
      id, VIEWS::WIRED::IN, GUI::NGA::Port::IN, port, node.ins[port], ORIGIN,
      shift, false, false);
  for (Whole port = 0; port < node.outs.size(); ++port) {
    block(
      id, VIEWS::WIRED::OUT, GUI::NGA::Port::OUT, port, node.outs[port],
      WIDE - HALF, shift, foreign, rooted);
    if (rooted && GRAPH::admitted(node.name, port) != NONE)
      ::knob(id, port, shift);
  }
}

}  // namespace

void SOUND::VIEWS::WIRED::SEAT::box(Whole index) {
  const GUI::Handle page = VIEWS::document();
  const Node &node = GRAPH::held().nodes[index];
  const String id = GUI::SAC::SEAT::named(WIRED::board().c_str(), index);
  BOARDS::place(
    page, WIRED::board().c_str(), "node", id, {}, {WIDE, WIRED::deep(node)});
  GUI::set(page, id.c_str(), GUI::Style{WIRED::dressed(node).c_str()});
  GUI::set(page, id.c_str(), GUI::Clipping{true});
  GUI::set(page, id.c_str(), GUI::Size{LETTER});
  GUI::set(page, id.c_str(), GUI::Depth{RAISED});
  WIRED::title(id, {AIR, INSET}, banded(), LETTER);
  const Whole shift = WIRED::surfaced(node) ? DEVISED : 0;
  if (shift != 0)
    WIRED::subtitle(id, {AIR, CELL}, {WIDE - AIR * HALVED, CELL}, SMALL);
  ::ports(id, node, shift);
  if (WIRED::dotted(node)) ::dot(id);
  if (node.seat != Node::ROOT && GRAPH::offered(node.name) != nullptr)
    ::face(id);
}
