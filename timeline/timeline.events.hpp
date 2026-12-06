// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "timeline.doors.hpp"

namespace SOUND::TIMELINE {

struct Crossed {
  Whole track = NONE, lane = 0, at = 0;
  Event event;
};

auto crossed(const Inventory &pool, Whole from, Whole to) -> Vector<Crossed>;

}  // namespace SOUND::TIMELINE
