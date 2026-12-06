// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "views.controls.hpp"
#include "views.internal.hpp"
#include "views.split.regions.hpp"

namespace {
using namespace SOUND;

void turned(const VIEWS::View *unit) {
  if (unit != nullptr && VIEWS::owns(unit->name, VIEWS::ZOOM))
    VIEWS::wheeled(
      *unit,
      GUI::NGA::GET::wheel(VIEWS::sheet(), VIEWS::GET::board(*unit).c_str()));
}

}  // namespace

void SOUND::VIEWS::wheeled() {
  ::turned(found(String(standing())));
  const Whole row = SPLIT::lower();
  if (row == NONE) return;
  const SPLIT::Turn turn(true);
  ::turned(&roster()[row]);
}

void SOUND::VIEWS::wheeled(const GUI::NGA::Wheel &turn) {
  const View *unit = found(String(standing()));
  if (unit != nullptr) wheeled(*unit, turn);
}
