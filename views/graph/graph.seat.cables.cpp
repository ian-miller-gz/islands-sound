// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/seat.hpp>

#include "../../graph.hpp"
#include "../../kind.hpp"
#include "../../text.hpp"
#include "../../timeline.hpp"
#include "graph.seat.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::ATTENTION::Mark;

constexpr STRING::Hot STEMS[] = {"dim", ""};
constexpr STRING::Hot HEARD = "heard";
constexpr STRING::Hot SAID = "graph.cable.channel";
constexpr Whole FIRST = 1;

auto rooted(const Mark &mark) -> String {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (mark.track >= tracks.size()) return {};
  const Vector<ARRANGEMENT::TRACK::Lane> &lanes = tracks[mark.track].lanes;
  if (mark.lane >= lanes.size() || lanes[mark.lane].kind != mark.kind)
    return {};
  return tracks[mark.track].root;
}

auto socket(
  const String &board, const String &node, STRING::Hot side, Whole port)
  -> String {
  return VIEWS::WIRED::socket(
    GUI::SAC::SEAT::named(board.c_str(), GRAPH::at(node)), side, port);
}

void dress(
  GUI::Handle page, const String &board, const Wire &wire, const Mark &mark) {
  const String from = ::socket(board, wire.from, VIEWS::WIRED::OUT, wire.out);
  const String to = ::socket(board, wire.to, VIEWS::WIRED::IN, wire.in);
  if (
    GRAPH::dormant(wire) ||
    !GUI::NGA::GET::linked(page, from.c_str(), to.c_str()))
    return;
  const Flag lit = wire.from != ::rooted(mark) || wire.out == mark.lane;
  const String stem(::STEMS[lit]);
  const Whole kind =
    GRAPH::held().nodes[GRAPH::at(wire.from)].outs[wire.out].kind;
  const String style = stem.empty() ? stem : stem + KIND::spoken(kind);
  GUI::NGA::connect(page, from.c_str(), to.c_str(), GUI::Style{style.c_str()});
}

auto first(const String &node, Whole kind) -> Whole {
  const Vector<Port> &ins = GRAPH::held().nodes[GRAPH::at(node)].ins;
  for (Whole in = 0; in < ins.size(); ++in)
    if (ins[in].kind == kind) return in;
  return NONE;
}

void hear(GUI::Handle page, const String &board, const Node &root, Whole out) {
  const Port &port = root.outs[out];
  const String from = ::socket(board, root.name, VIEWS::WIRED::OUT, out);
  const String label = TEXT::fill(::SAID, port.channel + ::FIRST);
  const String style = String(::HEARD) + KIND::spoken(port.kind);
  for (const GRAPH::Destination &each : GRAPH::destinations(root.name, out)) {
    const Whole in = ::first(each.node, port.kind);
    if (!each.heard || in == NONE) continue;
    const String to = ::socket(board, each.node, VIEWS::WIRED::IN, in);
    GUI::NGA::connect(
      page, from.c_str(), to.c_str(), GUI::NGA::Label{label.c_str()});
    GUI::NGA::connect(
      page, from.c_str(), to.c_str(), GUI::Style{style.c_str()});
  }
}

}  // namespace

auto SOUND::VIEWS::WIRED::marked() -> ATTENTION::Mark {
  return ATTENTION::viewed().mark;
}

void SOUND::VIEWS::WIRED::cables(GUI::Handle page, const String &board) {
  const Mark mark = marked();
  for (const Wire &wire : GRAPH::held().wires)
    if (GRAPH::rooted(wire.from)) ::dress(page, board, wire, mark);
  for (const Node &node : GRAPH::held().nodes)
    for (Whole out = 0; node.seat == Node::ROOT && out < node.outs.size();
         ++out)
      ::hear(page, board, node, out);
}
