// SPDX-License-Identifier: AGPL-3.0-or-later
#include <span>
#include <utility>

#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>

#include "../../graph.hpp"
#include "../../text.hpp"
#include "graph.menu.hpp"
#include "graph.replace.hpp"

namespace {
using namespace SOUND;

using VIEWS::WIRED::MENU::Act;

String about;
Vector<const Act *> run;

auto subjected(const String &target) -> Whole {
  const String bed = VIEWS::WIRED::board();
  for (Whole node = 0; node < GRAPH::held().nodes.size(); ++node)
    if (GUI::SAC::SEAT::named(bed.c_str(), node) == target) return node;
  return NONE;
}

void hang(
  const String &subject, std::span<const Act> acts, const GUI::NGA::Ask &ask) {
  ::about = subject;
  ::run.clear();
  Vector<String> rows, lines;
  for (const Act &act : acts)
    if (act.shown == nullptr || act.shown(subject)) {
      ::run.push_back(&act);
      rows.push_back(TEXT::get(act.label));
      lines.push_back(
        act.tip ? TEXT::get(act.tip) : VIEWS::TOOLTIPS::filled(act.label));
    }
  VIEWS::MENU::raise(rows, ask.x, ask.y, VIEWS::WIRED::WHOSE);
  VIEWS::MENU::tips(lines);
}

void took(Whole row) {
  const Vector<const Act *> held = std::exchange(::run, {});
  if (row < held.size()) held[row]->act(::about);
}

}  // namespace

void SOUND::VIEWS::WIRED::menu() {
  asking();
  if (!::run.empty()) {
    const Whole row = VIEWS::MENU::taken(WHOSE);
    if (row != NONE) return ::took(row);
    if (!VIEWS::MENU::standing()) ::run.clear();
  }
  const GUI::NGA::Ask ask = GUI::NGA::GET::asked(document());
  if (ask.board.empty() || ask.board != board() || ask.target.empty()) return;
  const Whole node = ::subjected(ask.target);
  if (node == NONE) return;
  const Node &held = GRAPH::held().nodes[node];
  if (held.seat == Node::RECORD) return;
  if (!GRAPH::rooted(held.name)) return ::hang(held.name, MENU::plugs(), ask);
  if (MENU::entered(held.name) != NONE) ::hang(held.name, MENU::roots(), ask);
}
