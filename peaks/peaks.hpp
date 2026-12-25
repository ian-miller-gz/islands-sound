// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../stock.hpp"

namespace SOUND::PEAKS {

constexpr Whole GRAIN = 64;
constexpr Whole STEP = 16;

struct Peak {
  Float least = 0.0f, most = 0.0f;
  Float power = 0.0f;
  auto operator==(const Peak &) const -> Flag = default;
};

struct Level {
  Vector<Vector<Peak>> tiers;
};

auto level(const Take &take) -> Level;

void keep(Whole stock, Level level);

auto peak(const Take &take, const Level &level, Whole from, Whole frames)
  -> Peak;

auto exact(const Take &take, const Level &level, Whole from, Whole frames)
  -> Peak;

auto joined(const Peak &one, Whole first, const Peak &two, Whole second)
  -> Peak;

namespace GET {

auto level(Whole stock) -> const Level &;

}  // namespace GET

}  // namespace SOUND::PEAKS
