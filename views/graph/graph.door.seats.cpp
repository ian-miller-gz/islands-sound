// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../commands.hpp"
#include "../../graph.hpp"
#include "../../history.hpp"
#include "../../kind.hpp"
#include "../../script.hpp"
#include "../../session.hpp"
#include "../../text.hpp"
#include "../views.refusals.hpp"
#include "graph.door.wired.hpp"
#include "graph.pick.hpp"
#include "graph.replace.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot REFUSED = "graph.notice.refused";
constexpr STRING::Hot UNOPENED = "graph.notice.unopened";
constexpr STRING::Hot UNSENT = "graph.notice.unsent";
constexpr STRING::Hot UNHEARD = "graph.notice.unheard";

auto mouth(const String &root) -> Whole {
  const Node &held = GRAPH::held().nodes[GRAPH::at(root)];
  for (Whole in = 0; in < held.ins.size(); ++in)
    if (held.ins[in].kind == KIND::AUDIO) return in;
  return NONE;
}

auto covered(const String &node) -> Graph {
  Graph facts = {.nodes = {GRAPH::held().nodes[GRAPH::at(node)]}};
  for (const Wire &wire : GRAPH::held().wires)
    if (wire.from == node || wire.to == node) facts.wires.push_back(wire);
  return facts;
}

auto lanes(const String &node, const String &root) -> Vector<Whole> {
  Vector<Whole> outs;
  if (!GRAPH::rooted(root)) return outs;
  for (const Port &in : VIEWS::WIRED::held(node).ins)
    outs.push_back(
      KIND::channelled(in.kind)
        ? VIEWS::WIRED::laned(VIEWS::WIRED::held(root), in.kind)
        : NONE);
  return outs;
}

}  // namespace

void SOUND::VIEWS::WIRED::take(const String &plugin) { take(plugin, String()); }

void SOUND::VIEWS::WIRED::take(const String &plugin, const String &lines) {
  HISTORY::begin();
  const String node = GRAPH::seat(plugin);
  String said = TEXT::get(::REFUSED);
  if (!node.empty()) {
    SESSION::seated(plugin);
    GRAPH::claim(node, steering());
    SCRIPT::write(node, lines);
    HISTORY::record({.act = "seat", .graph = ::covered(node)});
    said = REFUSALS::said(wired(node));
    land(node), joined(node);
  }
  HISTORY::end();
  GUI::set(document(), NOTICE, GUI::Text{said});
}

void SOUND::VIEWS::WIRED::surface(
  const String &plugin, const String &device, Whole lane) {
  const String node = GRAPH::surface(plugin, device);
  if (!node.empty()) {
    GRAPH::claim(node, steering());
    if (lane != 0) GRAPH::lane(node, lane);
    HISTORY::record(
      COMMANDS::feed(node, steering(), ::lanes(node, steering())));
    joined(node);
  }
  GUI::set(
    document(), NOTICE,
    GUI::Text{node.empty() ? TEXT::get(::UNOPENED) : String()});
}

void SOUND::VIEWS::WIRED::send(const String &root) {
  const String steered = steering();
  if (steered.empty()) return;
  const Vector<Port> &outs = GRAPH::held().nodes[GRAPH::at(steered)].outs;
  Whole out = NONE;
  for (Whole port = 0; port < outs.size() && out == NONE; ++port)
    if (outs[port].kind == KIND::AUDIO) out = port;
  const Whole in = ::mouth(root);
  const String refused =
    out == NONE  ? TEXT::get(::UNSENT)
    : in == NONE ? TEXT::get(::UNHEARD)
                 : REFUSALS::said(GRAPH::refusal(steered, out, root, in));
  if (refused.empty()) {
    GRAPH::hookup(steered, out, root, in);
    HISTORY::record(
      {.act = "wire", .graph = {.wires = {GRAPH::held().wires.back()}}});
  }
  GUI::set(document(), NOTICE, GUI::Text{refused});
}
