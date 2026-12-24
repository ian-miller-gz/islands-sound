// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "../views.choose.hpp"
#include "../views.menu.acts.hpp"
#include "../views.menu.internal.hpp"
#include "../views.split.hpp"
#include "piano.bars.hpp"

namespace {
using namespace SOUND;
namespace BARS = SOUND::VIEWS::ROLL::BARS;
namespace MENU = SOUND::VIEWS::MENU;

constexpr STRING::Hot WHOSE = "bars";
constexpr Whole FIRST = 0;

struct Asked {
  BARS::Bar bar;
  Vector<BARS::Row> rows;
};

VIEWS::Sided<Asked> asked;

auto standing() -> Flag {
  if (VIEWS::CHOOSE::standing()) return true;
  return MENU::standing() && MENU::raised().claim == ::WHOSE &&
         MENU::raised().from == VIEWS::document();
}

auto answered(const GUI::NGA::Ask &ask) -> Flag {
  const GUI::Position at = MENU::raised().ask;
  return MENU::standing() && at.x == ask.x && at.y == ask.y;
}

void raise(const BARS::Bar &bar, GUI::Position at) {
  ::asked() = {bar, BARS::offered(bar)};
  Vector<String> labels, tips;
  for (const BARS::Row &row : ::asked().rows) {
    labels.push_back(TEXT::get(row.label));
    tips.push_back(TEXT::get(row.tip));
  }
  MENU::raise(labels, at.x, at.y, ::WHOSE);
  MENU::tips(tips);
}

void pressed(const GUI::NGA::Ask &ask) {
  if (!ask.asked || ::answered(ask)) return;
  const BARS::Bar bar = BARS::pointed(ask);
  if (bar.to == bar.from) return;
  ::raise(bar, {ask.x, ask.y});
}

void keyed(GUI::Handle page) {
  if (!MENU::summoned(page)) return;
  const BARS::Bar bar = BARS::played();
  BARS::revealed(bar);
  ::raise(bar, BARS::hung(bar));
  GUI::set(VIEWS::SPLIT::home(), MENU::ROWS, GUI::Cursor{::FIRST});
}

void took() {
  const Whole row = MENU::taken(::WHOSE);
  if (row >= ::asked().rows.size()) return;
  const Asked held = ::asked();
  ::asked().rows.clear();
  held.rows[row].act(held.bar);
}

}  // namespace

void SOUND::VIEWS::ROLL::bars() {
  if (!papered()) return SHED::bars();
  const GUI::Handle page = document();
  ::took();
  ::pressed(GUI::NGA::GET::asked(page));
  ::keyed(page);
  if (::standing()) return BARS::washed(::asked().bar);
  SHED::bars();
}
