// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>

#include "score.doors.hpp"

namespace {
using SOUND::Force;

constexpr Float LOUDEST = 1.0f;
constexpr Float SOFTEST = LOUDEST / Float(Force::TOP);

auto written(Whole, Float velocity) -> Float { return velocity; }

auto scaled(Whole amount, Float velocity) -> Float {
  return std::clamp(
    velocity * Float(amount) / Float(Force::FULL), ::SOFTEST, ::LOUDEST);
}

auto fixed(Whole amount, Float) -> Float {
  return std::clamp(Float(amount) / Float(Force::TOP), ::SOFTEST, ::LOUDEST);
}

using Reader = Float (*)(Whole, Float);

constexpr Reader READERS[] = {::written, ::scaled, ::fixed};

}  // namespace

auto SOUND::SCORE::forced(const Force &force, Float velocity) -> Float {
  if (force.mode >= std::size(::READERS)) return velocity;
  return ::READERS[force.mode](force.amount, velocity);
}
