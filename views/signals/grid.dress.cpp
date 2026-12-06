// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "../lane/lane.mark.hpp"
#include "signals.grid.hpp"

namespace {
using namespace SOUND;

constexpr Whole TIERS = 2;
constexpr STRING::Hot DRESSES[][TIERS] = {
  {"gridbeat", "gridbar"}, {"scopebeat", "scopebar"}};

}  // namespace

auto SOUND::VIEWS::SIGNALS::GRID::dressed() -> Vector<GUI::SAC::LADDER::Mark> {
  return WARP::ruled(nullptr, axis(CROWD));
}

auto SOUND::VIEWS::SIGNALS::GRID::dress(Flag opens) -> STRING::Hot {
  const Flag scoped = VIEWS::LANE::GET::scoped() != nullptr;
  return ::DRESSES[Whole(scoped)][Whole(opens)];
}
