// SPDX-License-Identifier: AGPL-3.0-or-later
#include <numeric>

#include <island/gui/carry.hpp>

#include "piano.acts.hpp"
#include "piano.loose.hpp"
#include "piano.notice.hpp"
#include "piano.touch.hpp"

void SOUND::VIEWS::ROLL::dropped(GUI::Handle page) {
  if (!GUI::SAC::CARRY::GET::carried(page).empty()) return;
  Vector<Whole> slots(loose().size());
  std::iota(slots.begin(), slots.end(), Whole{0});
  discard(slots);
  GUI::SAC::CARRY::follow(page, {});
  if (!slots.empty()) GUI::set(page, NOTICE, GUI::Text{""});
}

void SOUND::VIEWS::ROLL::cut(GUI::Handle page) {
  copy(page);
  plucked(page);
}

auto SOUND::VIEWS::ROLL::rested(GUI::Handle page) -> Flag {
  const Vector<Loose> &afloat = loose();
  if (afloat.empty()) return false;
  if (!GUI::SAC::CARRY::GET::carried(page).empty()) return true;
  Vector<Fallen> fallen;
  for (Whole slot = 0; slot < afloat.size(); ++slot)
    fallen.push_back({slot, afloat[slot].at, afloat[slot].pitch});
  follow(land(page, fallen));
  return true;
}

void SOUND::VIEWS::ROLL::anchor(GUI::Handle page) { rested(page); }
