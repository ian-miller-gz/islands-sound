// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "render.internal.hpp"

namespace SOUND::RENDER::CUTS {

constexpr Whole ROOM = 64;

void owed();

void ended(Wave &wave, Whole node);

}  // namespace SOUND::RENDER::CUTS
