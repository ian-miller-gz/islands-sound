// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/nga.hpp>
#include <island/gui/stroke.hpp>

#include "arrangement.internal.hpp"

namespace SOUND::VIEWS::ARRANGEMENT {

void outtakes();
void outtakes(SHELL::Session &session);

}  // namespace SOUND::VIEWS::ARRANGEMENT

namespace SOUND::VIEWS::ARRANGEMENT::OUTTAKES {

struct Plate {
  Whole track = 0, lane = 0, band = 0, out = 0;
  Whole at = 0, frames = 0, stock = NONE;
  auto operator==(const Plate &) const -> Bool = default;
};

auto plates() -> const Vector<Plate> &;

auto pressed(Float across, Float down) -> Whole;

auto landed(const Plate &plate, const GUI::SAC::STROKE::Gesture &gesture)
  -> Whole;

void press(const GUI::SAC::STROKE::Gesture &gesture);

auto chosen() -> Whole;

auto shed() -> Flag;

auto asked(const GUI::Position &at, const GUI::NGA::Ask &ask) -> Flag;

void menu();

}  // namespace SOUND::VIEWS::ARRANGEMENT::OUTTAKES
