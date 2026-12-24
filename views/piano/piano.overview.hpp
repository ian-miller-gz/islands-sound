// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "piano.internal.hpp"

namespace SOUND::VIEWS::ROLL {

auto overview() -> VIEWS::Overview;

}  // namespace SOUND::VIEWS::ROLL

namespace SOUND::VIEWS::ROLL::OVERVIEW {

struct Drawn {
  Whole turn = NONE, reach = 0;
  Vector<Dash> dashes;
};

auto drawn() -> const Drawn &;

auto pulsed(Whole pulses) -> Float;

}  // namespace SOUND::VIEWS::ROLL::OVERVIEW
