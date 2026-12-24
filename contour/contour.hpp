// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../melody.hpp"
#include "../stock.hpp"

namespace SOUND::CONTOUR {

struct Found {
  Whole at = 0, frames = 0, pitch = 0;
  Integer cents = 0;
};

auto read(const Take &take, MELODY::Watch watch = nullptr) -> Vector<Found>;

}  // namespace SOUND::CONTOUR
