// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <iterator>

#include "views.hpp"
#include "views.split.regions.hpp"

namespace SOUND::VIEWS::RECALL {

struct Layout {
  String upper, lower;
  Whole held[std::size(SPLIT::REGIONS)] = {};
  Vector<String> raised;
};

constexpr Whole UPPER = 0, LOWER = 1, HELD = 2;
constexpr Whole RAISED = HELD + std::size(SPLIT::REGIONS);

void take();

void acted(Whole part);

void put();

}  // namespace SOUND::VIEWS::RECALL
