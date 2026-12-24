// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace SOUND::VIEWS {

void tuned(Whole track, Whole lane, Whole placement, Float strength);

auto tuning(Whole track, Whole lane, Whole placement) -> Flag;

}  // namespace SOUND::VIEWS
