// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "views.choose.internal.hpp"
#include "views.menu.internal.hpp"
#include "views.menu.marked.hpp"
#include "views.split.hpp"

namespace {
using namespace SOUND;
namespace CHOOSE = SOUND::VIEWS::CHOOSE;
namespace LISTS = SOUND::VIEWS::CHOOSE::LISTS;
namespace MENU = SOUND::VIEWS::MENU;
using CHOOSE::List;

VIEWS::WINDOWS::Each<CHOOSE::Choice> choice;

constexpr const List *EVERY[] = {
  &LISTS::KEYS, &LISTS::SCALES, &LISTS::TONICS, &LISTS::METRES};

auto listing() -> Flag {
  return MENU::standing() && std::ranges::any_of(::EVERY, [](const List *list) {
           return MENU::raised().claim == list->claim;
         });
}

auto ticks(Whole rows, Whole ticked) -> Vector<Flag> {
  Vector<Flag> held(rows, false);
  if (ticked < rows) held[ticked] = true;
  return held;
}

}  // namespace

auto SOUND::VIEWS::CHOOSE::held() -> Choice & { return ::choice(); }

void SOUND::VIEWS::CHOOSE::listed(
  const List &list, const Vector<String> &rows, const Vector<String> &tips,
  Whole ticked) {
  const Place &place = held().place;
  if (place.door.empty())
    MENU::raise(rows, place.at.x, place.at.y, list.claim, ticked);
  else
    MENU::raise(
      rows, list.claim, place.door.c_str(), ::ticks(rows.size(), ticked));
  MENU::tips(tips);
  const GUI::Handle home = SPLIT::home();
  MENU::raised().from = home;
  if (ticked < rows.size()) GUI::set(home, MENU::ROWS, GUI::Cursor{ticked});
}

void SOUND::VIEWS::CHOOSE::raise(Kind kind, Whole at, const Place &place) {
  held() = {kind, at, place, document(), {}};
  if (kind == KEY) return LISTS::KEYS.raise();
  if (kind == METRE) return LISTS::METRES.raise();
  FIELD::raise();
}

void SOUND::VIEWS::CHOOSE::raise(Kind kind, Whole at) {
  raise(kind, at, Place{MENU::raised().ask, MENU::raised().hung});
}

auto SOUND::VIEWS::CHOOSE::standing() -> Flag {
  return held().page == document() && (FIELD::standing() || ::listing());
}

void SOUND::VIEWS::CHOOSE::frame() {
  if (SPLIT::home() == GUI::NONE) return;
  for (const List *list : ::EVERY)
    if (const Whole row = MENU::taken(list->claim); row != NONE)
      return list->took(row);
  FIELD::frame();
}
