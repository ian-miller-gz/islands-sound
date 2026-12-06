// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../boards.hpp"
#include "views.internal.hpp"
#include "views.split.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot PANEL = "menu";
constexpr STRING::Hot ROWS = "menu.rows";
constexpr STRING::Hot ROOT = "root";
constexpr STRING::Hot VEILED = "menu", SOLID = "sheet";
constexpr Float WIDE = 176.0f;
constexpr Float FRAME = 12.0f, FOOT = 4.0f;
struct Raised {
  Vector<String> said;
  String claim;
  String hung;
  GUI::Position ask;
  GUI::Handle from = GUI::NONE;
  Float rise = 0.0f;
};
VIEWS::WINDOWS::Each<Raised> raised;

auto depth(GUI::Handle page) -> Float {
  const Float step =
    GUI::GET::pitch(page, ::ROWS) + GUI::GET::pad(page, ::ROWS);
  return ::FRAME + Float(::raised().said.size()) * step;
}

void worded(GUI::Handle page) {
  GUI::set(page, ::PANEL, GUI::Extent{::WIDE, ::depth(page)});
  GUI::set(page, ::ROWS, GUI::Rows{::raised().said.size()});
  const Whole first = GUI::GET::first(page, ::ROWS);
  for (Whole row = 0; first + row < ::raised().said.size(); ++row) {
    const String cell = std::format("{}.{}", ::ROWS, row);
    if (!GUI::GET::visibility(page, cell.c_str())) break;
    GUI::set(page, cell.c_str(), GUI::Text{::raised().said[first + row]});
  }
}

void pointed(GUI::Handle page) {
  const GUI::Position home = GUI::GET::origin(page, ::ROOT);
  const GUI::Extent field = GUI::GET::measured(page, ::ROOT);
  Float east = ::raised().ask.x - home.x, south = ::raised().ask.y - home.y;
  const Float over = ::raised().ask.y - ::raised().rise - home.y;
  if (field.w > 0.0f) east = std::min(east, field.w - ::WIDE);
  if (::raised().rise > 0.0f && south + ::depth(page) > field.h)
    south = over - ::FOOT - ::depth(page);
  if (field.h > 0.0f) south = std::min(south, field.h - ::depth(page));
  GUI::set(
    page, ::PANEL, GUI::Position{std::max(0.0f, east), std::max(0.0f, south)});
}

void hang(GUI::Handle page, STRING::Hot door) {
  const GUI::Handle from = ::raised().from;
  if (from == page) {
    GUI::set(page, ::PANEL, GUI::Position{0.0f, 0.0f});
    GUI::set(page, ::PANEL, GUI::Seat{door, GUI::BELOW, ::FOOT});
    return;
  }
  const GUI::Position at = GUI::GET::origin(from, door);
  const GUI::Extent size = GUI::GET::measured(from, door);
  ::raised().ask = {at.x, at.y + size.h + ::FOOT};
  ::raised().rise = size.h + ::FOOT;
  GUI::set(page, ::PANEL, GUI::Seat{});
}

}  // namespace

void SOUND::VIEWS::MENU::raise(
  const Vector<String> &rows, Float x, Float y, STRING::Hot whose) {
  const GUI::Handle page = SPLIT::home();
  ::raised().said = rows;
  ::raised().claim = whose;
  ::raised().hung.clear();
  ::raised().ask = {x, y};
  ::raised().rise = 0.0f;
  ::raised().from = VIEWS::document();
  GUI::set(page, ::PANEL, GUI::Seat{});
  ::worded(page);
  ::pointed(page);
  GUI::set(page, ::ROWS, GUI::Cursor{GUI::Cursor::NONE});
  veil(true);
  GUI::set(page, ::PANEL, GUI::Visibility{true});
}

void SOUND::VIEWS::MENU::raise(
  const Vector<String> &rows, STRING::Hot whose, STRING::Hot door) {
  const GUI::Handle page = SPLIT::home();
  ::raised().said = rows;
  ::raised().claim = whose;
  ::raised().hung = door;
  ::raised().rise = 0.0f;
  ::raised().from = VIEWS::document();
  ::hang(page, door);
  ::worded(page);
  if (::raised().from != page) ::pointed(page);
  GUI::set(page, ::ROWS, GUI::Cursor{GUI::Cursor::NONE});
  veil(true);
  GUI::set(page, ::PANEL, GUI::Visibility{true});
}

void SOUND::VIEWS::MENU::veil(Flag on) {
  GUI::set(SPLIT::home(), ::PANEL, GUI::Style{on ? ::VEILED : ::SOLID});
}

void SOUND::VIEWS::MENU::lower() {
  GUI::set(SPLIT::home(), ::PANEL, GUI::Visibility{false});
}

auto SOUND::VIEWS::MENU::standing() -> Flag {
  return GUI::GET::visibility(SPLIT::home(), ::PANEL);
}

auto SOUND::VIEWS::MENU::taken(STRING::Hot whose) -> Whole {
  const GUI::Handle page = SPLIT::home();
  if (!standing() || ::raised().claim != whose) return NONE;
  if (::raised().from != VIEWS::document()) return NONE;
  if (!GUI::GET::activated(page, ::ROWS)) return NONE;
  GUI::set(page, ::PANEL, GUI::Visibility{false});
  const Whole row = GUI::GET::cursor(page, ::ROWS);
  return row < ::raised().said.size() ? row : NONE;
}

void SOUND::VIEWS::MENU::frame() {
  const GUI::Handle page = SPLIT::home();
  if (page == GUI::NONE || !standing()) return;
  ::worded(page);
  if (::raised().hung.empty() || ::raised().from != page) ::pointed(page);
  if (VIEWS::elsewhere(::raised().hung.c_str(), ::PANEL)) lower();
}
