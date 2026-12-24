// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../commands.hpp"

namespace SOUND::VIEWS::GRID {

using Reader = COMMANDS::Grid (*)();
auto state(Reader reader) -> Flag;

}  // namespace SOUND::VIEWS::GRID

namespace SOUND::VIEWS::GET {

auto grid() -> COMMANDS::Grid;

}  // namespace SOUND::VIEWS::GET

namespace SOUND::VIEWS {

void quantized(Whole track, Whole lane, Whole placement, Float sense);

}  // namespace SOUND::VIEWS
