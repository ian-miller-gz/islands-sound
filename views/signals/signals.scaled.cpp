// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "signals.internal.hpp"

auto SOUND::VIEWS::SIGNALS::axis() -> VIEWS::Axis { return {board(), GRAIN}; }

auto SOUND::VIEWS::SIGNALS::scaled() -> Float { return AXIS::scaled(axis()); }

auto SOUND::VIEWS::SIGNALS::sunk() -> Float {
  return GUI::NGA::GET::zoom(document(), board().c_str()).down;
}
