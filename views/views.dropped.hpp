// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/gui.hpp>

#include "../commands.hpp"

namespace SOUND::VIEWS::DROPPED {

void frame();

auto files() -> const Vector<String> &;

auto at() -> GUI::Position;

auto loose() -> Flag;

void land(const COMMANDS::Land &seat);

void settle();

}  // namespace SOUND::VIEWS::DROPPED
