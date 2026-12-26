// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "stretch.hpp"

namespace SOUND::STRETCH {

constexpr Float SAME = 1.0f;

constexpr Whole WATCH = 4096;

auto length(const Take &take) -> Whole;

auto summed(const Take &take) -> Vector<Float>;

inline auto halted(Halt halt) -> Flag {
  return halt != nullptr && halt->load(std::memory_order_relaxed);
}

constexpr Exact CROSSINGS = 16.0;

auto kernel(Exact apart, Exact cutoff) -> Exact;

auto scaled(const Take &take, Float scale, Halt halt) -> Take;

auto resampled(const Take &take, Whole frames, Halt halt) -> Take;

}  // namespace SOUND::STRETCH
