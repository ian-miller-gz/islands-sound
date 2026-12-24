// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

#include "../../constants.hpp"

namespace SOUND::VIEWS::ROLL {

constexpr Whole GRAIN = 24;
constexpr Float HALF = 0.5f;

namespace DENSITY {
inline const CONSTANTS::Constant RESTING{
  "piano.density", "First roll spacing", 4.0f, 1.0f, 16.0f};
constexpr Float LEAST = 1.0f;
constexpr Float MOST = 16.0f;
}  // namespace DENSITY

namespace GET {

auto density() -> Float;

}  // namespace GET

inline auto grain() -> Float { return Float(GRAIN) / GET::density(); }

inline auto across(Whole pulses) -> Float {
  return Float(pulses) / Float(GRAIN) * GET::density();
}

inline auto across(Float place) -> Whole {
  return place <= 0.0f ? 0 : Whole(place / GET::density() + HALF) * GRAIN;
}

}  // namespace SOUND::VIEWS::ROLL
