// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "views.letters.hpp"
#include "views.menu.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::MENU::PANEL;
using VIEWS::MENU::ROWS;

constexpr STRING::Hot ROOT = "root";
const CONSTANTS::Constant WIDE{
  "menu.width", "Menu width", 176.0f, 96.0f, 400.0f};
constexpr Float LETTER = 14.0f, AIR = 16.0f;
constexpr Float FRAME = 12.0f, FOOT = 4.0f;

auto raised() -> VIEWS::MENU::Raised& { return VIEWS::MENU::raised(); }

auto depth(GUI::Handle page) -> Float {
  const Float step = GUI::GET::pitch(page, ROWS) + GUI::GET::pad(page, ROWS);
  const Float whole = ::FRAME + Float(::raised().said.size()) * step;
  const Float field = GUI::GET::measured(page, ::ROOT).h;
  return field > 0.0f ? std::min(whole, field) : whole;
}

auto breadth() -> Float {
  Whole columns = 0;
  for (const String& label : ::raised().said)
    columns = std::max<Whole>(columns, UNICODE::columns(label));
  const Float letters = Float(columns) * VIEWS::LETTERS::ADVANCE;
  return std::max<Float>(::WIDE, letters * ::LETTER + ::AIR);
}

}  // namespace

namespace SOUND::VIEWS::MENU::SEAT {

void rows(GUI::Handle page) {
  GUI::set(page, PANEL, GUI::Extent{::breadth(), ::depth(page)});
  GUI::set(page, ROWS, GUI::Rows{::raised().said.size()});
  const Whole first = GUI::GET::first(page, ROWS);
  for (Whole row = 0; first + row < ::raised().said.size(); ++row) {
    const String cell = std::format("{}.{}", ROWS, row);
    if (!GUI::GET::visibility(page, cell.c_str())) break;
    GUI::set(page, cell.c_str(), GUI::Text{::raised().said[first + row]});
  }
  noted(page);
}

void point(GUI::Handle page) {
  const GUI::Position home = GUI::GET::origin(page, ::ROOT);
  const GUI::Extent field = GUI::GET::measured(page, ::ROOT);
  Float east = ::raised().ask.x - home.x, south = ::raised().ask.y - home.y;
  const Float over = ::raised().ask.y - ::raised().rise - home.y;
  if (field.w > 0.0f) east = std::min(east, field.w - ::breadth());
  if (::raised().rise > 0.0f && south + ::depth(page) > field.h)
    south = over - ::FOOT - ::depth(page);
  if (field.h > 0.0f) south = std::min(south, field.h - ::depth(page));
  GUI::set(
    page, PANEL, GUI::Position{std::max(0.0f, east), std::max(0.0f, south)});
}

void hang(GUI::Handle page, STRING::Hot door) {
  const GUI::Handle on = ::raised().on;
  if (on == page) {
    GUI::set(page, PANEL, GUI::Position{0.0f, 0.0f});
    GUI::set(page, PANEL, GUI::Seat{door, GUI::BELOW, ::FOOT});
    return;
  }
  const GUI::Position at = GUI::GET::origin(on, door);
  const GUI::Extent size = GUI::GET::measured(on, door);
  ::raised().ask = {at.x, at.y + size.h + ::FOOT};
  ::raised().rise = size.h + ::FOOT;
  GUI::set(page, PANEL, GUI::Seat{});
}

}  // namespace SOUND::VIEWS::MENU::SEAT
