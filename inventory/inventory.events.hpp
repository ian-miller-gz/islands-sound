// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "inventory.hpp"

namespace SOUND::INVENTORY {

auto cue(Whole stock, const Event &event) -> Flag;
auto uncue(Whole stock, Whole at) -> Flag;
auto cued(Whole stock, Whole at) -> const Event *;

}  // namespace SOUND::INVENTORY
