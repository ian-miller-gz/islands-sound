// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../graph.hpp"
#include "graph.seat.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::VIEWS::WIRED::SEAT;
using VIEWS::WIRED::WIDE;

auto marked(const Node &node, Side side, Whole port) -> STRING::Hot {
  if (GRAPH::joined(node.name, side, port) > 0) return LANDED;
  if (GRAPH::slackened(node.name, side, port) > 0) return SLACK;
  const Flag taking = node.seat == Node::RECORD && side == Side::IN;
  return taking && GRAPH::blocked(node.claim, port) ? BLOCKED
                                                    : VIEWS::WIRED::RESTING;
}

}  // namespace

void SOUND::VIEWS::WIRED::SEAT::titled(Whole index, const String &box) {
  const GUI::Handle page = VIEWS::document();
  const Node &node = GRAPH::held().nodes[index];
  const GUI::Extent band = banded();
  GUI::set(
    page, (box + "." + WIRED::NAME).c_str(),
    GUI::Text{
      LETTERS::cropped(VIEWS::named(node.name), band.w, LETTER).c_str()});
  if (!WIRED::surfaced(node)) return;
  GUI::set(
    page, (box + "." + WIRED::DEVICE).c_str(),
    GUI::Text{
      LETTERS::cropped(WIRED::subtitled(node), WIDE - AIR * HALVED, SMALL)
        .c_str()});
}

void SOUND::VIEWS::WIRED::SEAT::worn(Whole index, const String &box) {
  const GUI::Handle page = VIEWS::document();
  const Node &node = GRAPH::held().nodes[index];
  const Flag chosen = GUI::NGA::GET::selected(page, box.c_str());
  const String dress = WIRED::dressed(node);
  GUI::set(
    page, box.c_str(),
    GUI::Style{
      node.quiet ? WIRED::QUIET
      : chosen   ? MARKED
                 : dress.c_str()});
  if (!WIRED::dotted(node)) return;
  const String id = box + "." + WIRED::QUIET;
  GUI::set(page, id.c_str(), GUI::Text{node.quiet ? WIRED::RESTING : LANDED});
}

void SOUND::VIEWS::WIRED::SEAT::knobbed(Whole index, const String &box) {
  const Node &node = GRAPH::held().nodes[index];
  if (node.seat != Node::ROOT) return;
  const GUI::Handle page = VIEWS::document();
  for (Whole out = 0; out < node.outs.size(); ++out)
    if (GRAPH::admitted(node.name, out) != NONE)
      GUI::set(
        page, WIRED::knob(box, out).c_str(),
        GUI::Text{node.outs[out].bypassed ? BYPASSED : PLAYING});
}

void SOUND::VIEWS::WIRED::SEAT::barred(Whole index, const String &box) {
  const Node &node = GRAPH::held().nodes[index];
  const Flag taking = node.seat == Node::RECORD;
  if (!taking && node.seat != Node::ROOT) return;
  const Side side = taking ? Side::IN : Side::OUT;
  const STRING::Hot faced = taking ? WIRED::IN : WIRED::OUT;
  const Vector<Port> &ports = taking ? node.ins : node.outs;
  const GUI::Handle page = VIEWS::document();
  for (Whole port = 0; port < ports.size(); ++port)
    GUI::set(
      page, WIRED::socket(box, faced, port).c_str(),
      GUI::Text{::marked(node, side, port)});
}
