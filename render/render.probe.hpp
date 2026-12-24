// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/audio.hpp>

#include "../score.hpp"

namespace SOUND::RENDER::PROBE {

void ask();

auto first() -> Whole;

void clicked(AUDIO::Sample *into, Whole made, Whole run);

}  // namespace SOUND::RENDER::PROBE
