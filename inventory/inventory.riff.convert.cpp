// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "../stretch.hpp"
#include "inventory.internal.hpp"
#include "inventory.riff.hpp"

auto SOUND::INVENTORY::RIFF::converted(const Vector<Float> &lane, Whole rate)
  -> Vector<Float> {
  if (rate == RATE || rate == 0 || lane.empty()) return lane;
  const Exact step = Exact(rate) / Exact(RATE);
  const auto frames = static_cast<Whole>(std::ceil(Exact(lane.size()) / step));
  return STRETCH::resampled(lane, step, frames);
}
