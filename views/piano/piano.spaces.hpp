// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "piano.internal.hpp"

namespace SOUND::VIEWS::ROLL {

constexpr Float SPACE = 2.0f * STEP;
constexpr Float EM = 4.0f * SPACE;
constexpr Float BASELINE = 0.7974f;
struct Ink {
  Float west = 0.0f, wide = 0.0f, rise = 0.0f;
};
constexpr Ink INK = {0.05f, 0.31f, 0.135f};
constexpr Float LIFT = HALF * (STEP - SPACE);

}  // namespace SOUND::VIEWS::ROLL
