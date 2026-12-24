// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.motion.hpp"
#include "views.tools.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::VIEWS::TOOLS;

struct Place {
  GUI::Position home, at, from, to;
  GUI::Extent room;
  Float since = 0.0f;
  Whole born = 0;
  Flag homed = false, known = false, stale = true;
};

VIEWS::WINDOWS::Each<Place> places;

auto rested(GUI::Handle page, GUI::Position at, Flag chosen) -> GUI::Position {
  const Float west = window(page).w - plate(page).w;
  const GUI::Position from = {at.x + west, at.y};
  const GUI::Position to = rest(page, chosen ? from : sunk(page, from));
  return {to.x - west, to.y};
}

auto wanted(GUI::Handle page, const Place &place) -> GUI::Position {
  const Flag chosen = place.at != place.home;
  if (chosen && within(page, place.at) == place.at) return place.at;
  return rested(page, place.at, chosen);
}

void homed(GUI::Handle page, Place &place) {
  if (!place.homed) place.home = GUI::GET::position(page, HANDLE);
  if (!place.known) place.at = place.to = place.home;
  place.homed = place.known = true;
}

void write(GUI::Handle page, GUI::Position at) {
  if (GUI::GET::position(page, HANDLE) != at) GUI::set(page, HANDLE, at);
}

void heard(GUI::Handle page, Place &place) {
  if (!GUI::GET::moved(page, HANDLE)) return;
  place.at = place.to = within(page, GUI::GET::position(page, HANDLE));
}

void travel(GUI::Handle page, Place &place) {
  const GUI::Extent room = window(page);
  const GUI::Position to = wanted(page, place);
  const Flag jumps =
    place.stale || room.w != place.room.w || room.h != place.room.h;
  if (jumps || to != place.to) {
    place.from = jumps ? to : GUI::GET::position(page, HANDLE);
    place.since = VIEWS::MOTION::now();
  }
  place.to = to;
  place.room = room;
  place.stale = false;
  const Float share = VIEWS::MOTION::gone(place.since);
  write(
    page, {VIEWS::MOTION::between(place.from.x, to.x, share),
           VIEWS::MOTION::between(place.from.y, to.y, share)});
}

}  // namespace

void SOUND::VIEWS::TOOLS::seat() {
  const GUI::Handle page = TOOLS::page();
  if (page == GUI::NONE || window(page).w <= 0.0f) return;
  lay(page);
  ::Place &place = ::places();
  if (reborn(place.born)) place.stale = true;
  ::homed(page, place);
  hold(page);
  press(page);
  if (GET::docked()) return void(place.stale = true);
  if (gripped()) return drag(page);
  ::heard(page, place);
  dropped();
  if (String(set()) == BARE) return void(place.stale = true);
  ::travel(page, place);
}

void SOUND::VIEWS::TOOLS::place(GUI::Position at) {
  ::places().at = ::places().to = at;
  ::places().known = true;
  ::places().stale = true;
}

auto SOUND::VIEWS::TOOLS::GET::place() -> GUI::Position {
  return ::places().at;
}

auto SOUND::VIEWS::TOOLS::GET::stand() -> GUI::Position {
  return ::places().to;
}
