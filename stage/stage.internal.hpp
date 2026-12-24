// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <threads/shared.hpp>

#include "stage.hpp"

namespace SOUND::STAGE {

constexpr Whole SIDES = 2;
constexpr Float FULL = 1.0f;

struct Ramp {
  Float at = FULL, goal = FULL, step = 0.0f;
  Whole left = 0;
};

struct Level {
  THREADS::Shared<Float> held[PARAMETERS] = {UNITY, CENTRE};
  THREADS::Shared<Float> peaks[SIDES] = {0.0f, 0.0f};
  Ramp ramps[SIDES];
  Flag fresh = true;
};

auto clamped(Whole parameter, Float value) -> Float;

}  // namespace SOUND::STAGE
