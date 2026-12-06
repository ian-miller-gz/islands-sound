// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../transport.hpp"
#include "render.hpp"

namespace SOUND::RENDER::CLICK {

auto ticked(const TRANSPORT::Statement &want, Whole run) -> const Float *;

struct Struck {
  Whole strokes = 0, accents = 0;
};
auto struck() -> Struck;

}  // namespace SOUND::RENDER::CLICK
