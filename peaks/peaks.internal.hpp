// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <limits>

#include "peaks.hpp"

namespace SOUND::PEAKS {

constexpr Peak OPEN = {
  std::numeric_limits<Float>::max(), std::numeric_limits<Float>::lowest()};

auto scan(const Take &take, Whole from, Whole to) -> Peak;

auto length(const Take &take) -> Whole;

auto shared(Whole count, Whole each) -> Whole;

auto mean(Peak peak, Float count) -> Peak;

struct Tier {
  const Vector<Peak> &buckets;
  Whole span = 0, length = 0;
  auto fold(Peak peak, Whole from, Whole to) const -> Peak;
};

}  // namespace SOUND::PEAKS
