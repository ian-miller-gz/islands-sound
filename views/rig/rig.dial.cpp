// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/tip.hpp>

#include "../views.letters.hpp"
#include "rig.hpp"

auto SOUND::VIEWS::RIG::typing(GUI::Handle page, const String &dial) -> Flag {
  return String(GUI::GET::editing(page)) == dial && GUI::GET::seated(page);
}

auto SOUND::VIEWS::RIG::rested(GUI::Handle page, const String &dial) -> Flag {
  const Float resting = GUI::GET::dial(page, dial.c_str()).resting;
  return GUI::GET::clicked(page, dial.c_str()) &&
         GUI::GET::value(page, dial.c_str()) == resting;
}

void SOUND::VIEWS::RIG::fill(
  GUI::Handle page, const String &dial, const String &run) {
  GUI::set(page, dial.c_str(), GUI::Text{run});
  GUI::set(page, dial.c_str(), GUI::Caret{.at = run.size(), .from = 0});
}

void SOUND::VIEWS::RIG::open(
  GUI::Handle page, const String &dial, const String &whole,
  const String &cut) {
  const String run = GUI::GET::text(page, dial.c_str());
  if (run != whole && run == cut) fill(page, dial, whole);
}

void SOUND::VIEWS::RIG::title(
  GUI::Handle page, const String &cell, const String &whole) {
  const String id = cell + "." + NAMED;
  const String shown =
    LETTERS::cropped(whole, GUI::GET::extent(page, id.c_str()).w, LETTER);
  GUI::set(page, id.c_str(), GUI::Text{shown});
  GUI::TIP::note(page, id.c_str(), shown == whole ? String() : whole);
}

void SOUND::VIEWS::RIG::draw(
  GUI::Handle page, const String &cell, const Shown &shown) {
  const String dial = cell + "." + DIALLED;
  stand(page, dial, shown.published, shown.value);
  if (shown.choice) return wear(page, cell, shown.published, shown.value);
  if (typing(page, dial)) return;
  const String said = fitted(page, dial, shown.said);
  GUI::set(
    page, dial.c_str(), GUI::Text{lamped(shown.published, shown.value, said)});
}
