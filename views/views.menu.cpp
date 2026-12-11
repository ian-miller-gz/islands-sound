// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.internal.hpp"
#include "views.menu.internal.hpp"
#include "views.split.hpp"
#include "views.tools.hpp"

namespace {
using namespace SOUND;
using VIEWS::MENU::PANEL;
using VIEWS::MENU::ROWS;

constexpr STRING::Hot VEILED = "menu", SOLID = "sheet";
VIEWS::WINDOWS::Each<VIEWS::MENU::Raised> held;

auto raised() -> VIEWS::MENU::Raised & { return ::held(); }

}  // namespace

auto SOUND::VIEWS::MENU::raised() -> Raised & { return ::held(); }

void SOUND::VIEWS::MENU::raise(
  const Vector<String> &rows, Float x, Float y, STRING::Hot whose) {
  tips({});
  const GUI::Handle page = SPLIT::home();
  ::raised().said = rows;
  ::raised().claim = whose;
  ::raised().hung.clear();
  ::raised().ask = {x, y};
  ::raised().rise = 0.0f;
  ::raised().from = ::raised().on = VIEWS::document();
  GUI::set(page, PANEL, GUI::Seat{});
  SEAT::rows(page);
  SEAT::point(page);
  GUI::set(page, ROWS, GUI::Cursor{GUI::Cursor::NONE});
  veil(true);
  GUI::set(page, PANEL, GUI::Visibility{true});
}

void SOUND::VIEWS::MENU::raise(
  const Vector<String> &rows, STRING::Hot whose, STRING::Hot door) {
  tips({});
  const GUI::Handle page = SPLIT::home();
  ::raised().said = rows;
  ::raised().claim = whose;
  ::raised().hung = door;
  ::raised().rise = 0.0f;
  ::raised().from = VIEWS::document();
  ::raised().on = VIEWS::TOOLS::holds(door) ? page : VIEWS::document();
  SEAT::hang(page, door);
  SEAT::rows(page);
  if (::raised().on != page) SEAT::point(page);
  GUI::set(page, ROWS, GUI::Cursor{GUI::Cursor::NONE});
  veil(true);
  GUI::set(page, PANEL, GUI::Visibility{true});
}

void SOUND::VIEWS::MENU::veil(Flag on) {
  GUI::set(SPLIT::home(), PANEL, GUI::Style{on ? ::VEILED : ::SOLID});
}

void SOUND::VIEWS::MENU::lower() {
  GUI::set(SPLIT::home(), PANEL, GUI::Visibility{false});
}

auto SOUND::VIEWS::MENU::standing() -> Flag {
  return GUI::GET::visibility(SPLIT::home(), PANEL);
}

auto SOUND::VIEWS::MENU::taken(STRING::Hot whose) -> Whole {
  const GUI::Handle page = SPLIT::home();
  if (!standing() || ::raised().claim != whose) return NONE;
  if (::raised().from != VIEWS::document()) return NONE;
  if (!GUI::GET::activated(page, ROWS)) return NONE;
  GUI::set(page, PANEL, GUI::Visibility{false});
  const Whole row = GUI::GET::cursor(page, ROWS);
  return row < ::raised().said.size() ? row : NONE;
}

void SOUND::VIEWS::MENU::frame() {
  const GUI::Handle page = SPLIT::home();
  if (page == GUI::NONE || !standing()) return;
  SEAT::rows(page);
  if (::raised().hung.empty() || ::raised().on != page) SEAT::point(page);
  if (VIEWS::elsewhere(::raised().hung.c_str(), PANEL)) lower();
}
