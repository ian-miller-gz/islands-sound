// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "inventory.internal.hpp"

auto SOUND::INVENTORY::RIFF::clipped(const Vector<Vector<Float>> &lanes)
  -> Whole {
  Whole over = 0;
  for (const Vector<Float> &lane : lanes)
    over += std::ranges::count_if(
      lane, [](Float value) { return value > 1.0f || value < -1.0f; });
  return over;
}

auto SOUND::INVENTORY::RIFF::silent(const Vector<Vector<Float>> &lanes)
  -> Flag {
  const Float step = 1.0f / SCALE;
  for (const Vector<Float> &lane : lanes)
    for (const Float value : lane)
      if (value >= step || value <= -step) return false;
  return true;
}
