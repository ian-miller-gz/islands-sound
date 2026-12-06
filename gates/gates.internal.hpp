// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "gates.hpp"

namespace SOUND::GATES::SURFACE {

constexpr Whole ROWS = OP + 1;
constexpr Float LEAST = 0.0f;
constexpr Float MOST = COUNT - 1;
constexpr Float RESTING = LEAST;

auto parameters(void *instance) -> Whole;
auto name(void *instance, Whole index) -> String;
auto reading(void *instance, Whole index) -> String;
auto held(void *instance, Whole index) -> Float;
auto control(void *instance, Whole index, AUDIO::PLUGIN::Control &out) -> Flag;

}  // namespace SOUND::GATES::SURFACE
