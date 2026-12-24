// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace SOUND::TIMELINE {

struct Placed {
  Whole track = 0, lane = 0, clip = 0;
  auto operator==(const Placed &) const -> Flag = default;
};

void alone(const Vector<Placed> &clips);

auto sounds(const Placed &clip) -> Flag;

}  // namespace SOUND::TIMELINE
