// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "../boards.hpp"
#include "../text.hpp"
#include "views.menu.acts.hpp"

namespace {
using namespace SOUND;
using VIEWS::MENU::Act;

constexpr STRING::Hot ROWS = "menu.rows";
constexpr Whole FIRST = 0;
constexpr Float GAP = 4.0f;

struct Raised {
  String list;
  Whole row = NONE;
  Vector<Whole> run;
};
Raised raised;

void hang(GUI::Handle page, const Vector<String> &labels, STRING::Hot list) {
  const String door = VIEWS::MENU::GET::door();
  const GUI::Position at = GUI::GET::origin(page, door.c_str());
  const GUI::Extent size = GUI::GET::measured(page, door.c_str());
  VIEWS::MENU::raise(labels, at.x, at.y + size.h + ::GAP, list);
  GUI::set(page, ::ROWS, GUI::Cursor{::FIRST});
}

auto shown(const Vector<Act> &acts, Whole row) -> Vector<Whole> {
  Vector<Whole> run;
  for (Whole at = 0; at < acts.size(); ++at)
    if (acts[at].shown == nullptr || acts[at].shown(row)) run.push_back(at);
  return run;
}

auto took(STRING::Hot list, const Vector<Act> &acts) -> Flag {
  if (::raised.list != list) return false;
  const Whole taken = VIEWS::MENU::taken(list);
  const Raised held = ::raised;
  if (taken == NONE && VIEWS::MENU::standing()) return false;
  ::raised = {};
  if (taken == NONE || taken >= held.run.size()) return false;
  const Act &act = acts[held.run[taken]];
  if (act.act != nullptr) act.act(held.row);
  return true;
}

}  // namespace

auto SOUND::VIEWS::MENU::offer(
  GUI::Handle page, STRING::Hot list, const Vector<Act> &acts) -> Flag {
  if (::took(list, acts)) return true;
  const Whole asking = asked(page, list);
  const Whole row = asking == NONE ? keyed(page, list) : asking;
  if (row == NONE) return false;
  const Vector<Whole> run = ::shown(acts, row);
  if (run.empty()) return false;
  Vector<String> labels, lines;
  for (const Whole at : run) {
    labels.push_back(TEXT::get(acts[at].word));
    lines.push_back(
      acts[at].tip ? TEXT::get(acts[at].tip) : TOOLTIPS::filled(acts[at].word));
  }
  const GUI::NGA::Ask ask = GUI::NGA::GET::asked(page);
  ::raised = {.list = list, .row = row, .run = run};
  if (asking == NONE)
    ::hang(page, labels, list);
  else
    raise(labels, ask.x, ask.y, list);
  MENU::tips(lines);
  return false;
}
