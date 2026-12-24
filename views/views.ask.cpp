// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include <island/gui/tip.hpp>

#include "../score.hpp"
#include "../text.hpp"
#include "views.ask.hpp"
#include "views.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot PANEL = "ask";
constexpr STRING::Hot HEAD = "ask.head";
constexpr STRING::Hot NOTE = "ask.note";
constexpr STRING::Hot DOORS[] = {"ask.one", "ask.two", "ask.three"};
constexpr Whole LAST = 2;

VIEWS::ASK::Plate plate;
String claim;
Flag up = false;
Flag seated = false;
Flag spent = false;
Whole answer = NONE;

auto door(Whole seat) -> Whole {
  const Whole count = ::plate.doors.size();
  if (seat == ::LAST) return count == 0 ? NONE : count - 1;
  return seat + 1 < count ? seat : NONE;
}

void take(Whole door) {
  ::answer = door;
  ::up = false;
  ::spent = true;
}

void said(GUI::Handle page, Whole seat) {
  const Whole door = ::door(seat);
  GUI::set(page, ::DOORS[seat], GUI::Visibility{door != NONE});
  if (door == NONE) return GUI::TIP::note(page, ::DOORS[seat], String());
  const String &answer = ::plate.doors[door];
  GUI::set(page, ::DOORS[seat], GUI::Text{TEXT::get(answer)});
  GUI::TIP::note(page, ::DOORS[seat], TEXT::get(answer + GUI::TIP::HINT));
}

void dressed(GUI::Handle page) {
  GUI::set(page, ::HEAD, GUI::Text{::plate.head});
  GUI::set(page, ::NOTE, GUI::Text{::plate.note});
  for (Whole seat = 0; seat <= ::LAST; ++seat) ::said(page, seat);
  if (!std::exchange(::seated, true))
    GUI::edit(page, ::DOORS[::plate.grave ? ::LAST : 0]);
}

}  // namespace

void SOUND::VIEWS::ASK::raise(STRING::Hot whose, const Plate &plate) {
  ::plate = plate;
  ::claim = whose;
  ::up = true;
  ::seated = false;
  ::answer = NONE;
}

auto SOUND::VIEWS::ASK::taken(STRING::Hot whose) -> Whole {
  if (::up || ::claim != whose) return NONE;
  return std::exchange(::answer, NONE);
}

void SOUND::VIEWS::ASK::lower(STRING::Hot whose) {
  if (::claim == whose) ::up = false;
}

auto SOUND::VIEWS::ASK::claimed(STRING::Hot whose) -> Flag {
  return ::claim == whose;
}

auto SOUND::VIEWS::ASK::standing() -> Flag { return ::up; }

auto SOUND::VIEWS::ASK::busy() -> Flag { return ::up || ::spent; }

void SOUND::VIEWS::ASK::frame() {
  const GUI::Handle page = document();
  ::spent = false;
  GUI::set(page, ::PANEL, GUI::Visibility{::up});
  if (!::up) return;
  ::dressed(page);
  for (Whole seat = 0; seat <= ::LAST; ++seat)
    if (::door(seat) != NONE && GUI::GET::clicked(page, ::DOORS[seat]))
      return ::take(::door(seat));
  if (VIEWS::escaped()) ::take(::door(::LAST));
}

auto SOUND::VIEWS::ASK::stated() -> String {
  if (!::up) return {};
  String doors;
  for (const String &door : ::plate.doors)
    doors += (doors.empty() ? "" : "|") + TEXT::get(door);
  return "ask " + ::claim + ": " + ::plate.note + " [" + doors + "]";
}
