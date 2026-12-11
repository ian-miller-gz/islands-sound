// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.tools.hpp"

namespace {
using namespace SOUND;

struct Place {
  GUI::Position at, written;
  Whole born = 0;
  Flag known = false, stale = true;
};

VIEWS::WINDOWS::Each<Place> places;

void heard(GUI::Handle page) {
  ::Place &held = ::places();
  if (!held.known) held.at = GUI::GET::position(page, VIEWS::TOOLS::HANDLE);
  held.known = true;
  if (VIEWS::TOOLS::GET::docked()) return;
  if (GUI::GET::moved(page, VIEWS::TOOLS::HANDLE))
    held.at = GUI::GET::position(page, VIEWS::TOOLS::HANDLE);
}

}  // namespace

void SOUND::VIEWS::TOOLS::seat() {
  const GUI::Handle page = TOOLS::page();
  if (page == GUI::NONE) return;
  lay(page);
  ::Place &held = ::places();
  if (reborn(held.born)) held.stale = true;
  ::heard(page);
  hold(page);
  if (GET::docked()) return void(held.stale = true);
  if (!held.stale && held.at == held.written) return;
  GUI::set(page, HANDLE, held.at);
  held.written = held.at;
  held.stale = false;
}

void SOUND::VIEWS::TOOLS::place(GUI::Position at) {
  ::places().at = at;
  ::places().known = true;
}

auto SOUND::VIEWS::TOOLS::GET::place() -> GUI::Position {
  return ::places().at;
}
