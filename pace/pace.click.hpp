// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "pace.hpp"

namespace SOUND::PACE::CLICK {

constexpr Whole LENGTH = 144, COUNT = 4, GAP = RATE * 3 / 4;

auto shaped(Whole frame) -> Float;

auto found(const Vector<Float> &sound, Whole from, Whole to) -> Whole;

auto agreed(Vector<Integer> delays, Integer &delay) -> Flag;

}  // namespace SOUND::PACE::CLICK
