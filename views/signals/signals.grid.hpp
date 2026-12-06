// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/ladder.hpp>

#include "signals.internal.hpp"

namespace SOUND::VIEWS::SIGNALS::GRID {

constexpr Float CROWD = 20.0f;

auto dressed() -> Vector<GUI::SAC::LADDER::Mark>;

auto dress(Flag opens) -> STRING::Hot;

}  // namespace SOUND::VIEWS::SIGNALS::GRID
