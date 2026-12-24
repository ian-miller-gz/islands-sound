// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "views.choose.internal.hpp"
#include "views.split.hpp"
#include "views.tools.hpp"

namespace {
using namespace SOUND;
namespace CHOOSE = SOUND::VIEWS::CHOOSE;
using VIEWS::SPLIT::home;

constexpr STRING::Hot PLATE = "choose", HEAD = "choose.head",
                      VALUE = "choose.value", ROOT = "root";
constexpr Float FOOT = 4.0f, EDGE = 0.0f;

VIEWS::WINDOWS::Each<Flag> fresh;

auto hung() -> GUI::Position {
  const CHOOSE::Place &place = CHOOSE::held().place;
  if (place.door.empty()) return place.at;
  const STRING::Hot door = place.door.c_str();
  const GUI::Handle on =
    VIEWS::TOOLS::holds(door) ? ::home() : CHOOSE::held().page;
  const GUI::Position at = GUI::GET::origin(on, door);
  return {at.x, at.y + GUI::GET::measured(on, door).h + ::FOOT};
}

void seated(GUI::Handle page) {
  const GUI::Position root = GUI::GET::origin(page, ::ROOT);
  const GUI::Extent field = GUI::GET::measured(page, ::ROOT);
  const GUI::Extent size = GUI::GET::extent(page, ::PLATE);
  const GUI::Position at = ::hung();
  const Float east = std::min(at.x - root.x, field.w - size.w);
  const Float south = std::min(at.y - root.y, field.h - size.h);
  GUI::set(
    page, ::PLATE,
    GUI::Position{std::max(::EDGE, east), std::max(::EDGE, south)});
}

void selected(GUI::Handle page) {
  const Whole letters = String(GUI::GET::text(page, ::VALUE)).size();
  GUI::edit(page, ::VALUE);
  GUI::set(page, ::VALUE, GUI::Caret{letters, 0});
}

void lower(GUI::Handle page) {
  GUI::set(page, ::PLATE, GUI::Visibility{false});
  if (String(GUI::GET::editing(page)) == ::VALUE) GUI::edit(page, "");
}

}  // namespace

void SOUND::VIEWS::CHOOSE::FIELD::raise() {
  const GUI::Handle page = ::home();
  GUI::set(page, ::HEAD, GUI::Text{VALUES::head(held().kind)});
  GUI::set(page, ::VALUE, GUI::Text{VALUES::worded(held())});
  ::seated(page);
  GUI::set(page, ::PLATE, GUI::Visibility{true});
  ::selected(page);
  ::fresh() = true;
}

auto SOUND::VIEWS::CHOOSE::FIELD::standing() -> Flag {
  return GUI::GET::visibility(::home(), ::PLATE);
}

void SOUND::VIEWS::CHOOSE::FIELD::frame() {
  if (!standing()) return;
  const GUI::Handle page = ::home();
  ::seated(page);
  if (GUI::GET::committed(page, ::VALUE)) {
    const String run = GUI::GET::text(page, ::VALUE);
    return VALUES::entered(held(), run) ? ::lower(page) : ::selected(page);
  }
  if (std::exchange(::fresh(), false)) return;
  if (VIEWS::elsewhere("", ::PLATE)) ::lower(page);
}
