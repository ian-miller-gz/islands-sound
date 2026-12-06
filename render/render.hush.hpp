// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common/types.hpp>

namespace SOUND::RENDER::HUSH {

struct Rest {
  Flag whole = false;
  Vector<Flag> outs;
  auto operator==(const Rest &) const -> bool = default;
};

auto stated() -> Vector<Rest>;

auto drifted() -> Flag;

void carried(const Vector<Rest> &rests);

}  // namespace SOUND::RENDER::HUSH
