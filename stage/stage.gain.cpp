// SPDX-License-Identifier: AGPL-3.0-or-later
#include "stage.internal.hpp"

#include <cmath>
#include <numbers>

namespace {
using namespace SOUND;

constexpr Float TEN = 10.0f, DECIBELS = 20.0f, HALF = 0.5f;
constexpr Float QUARTER = std::numbers::pi_v<Float> * HALF * HALF;

}  // namespace

auto SOUND::STAGE::gained(Float volume) -> Float {
  if (volume <= SILENT) return 0.0f;
  return volume == UNITY ? FULL : std::pow(::TEN, volume / ::DECIBELS);
}

auto SOUND::STAGE::loud(Float amplitude) -> Float {
  return ::DECIBELS * std::log10(amplitude);
}

auto SOUND::STAGE::panned(Float pan, Whole channel) -> Float {
  if (pan == CENTRE || channel >= SIDES) return FULL;
  const Float turn = (pan / RIGHT + FULL) * ::QUARTER;
  if (pan <= LEFT || pan >= RIGHT)
    return (pan > CENTRE) == (channel == 1) ? std::numbers::sqrt2_v<Float>
                                            : 0.0f;
  return std::numbers::sqrt2_v<Float> *
         (channel == 0 ? std::cos(turn) : std::sin(turn));
}
