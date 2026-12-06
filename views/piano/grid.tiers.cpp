// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../transport.hpp"
#include "../lane/lane.mark.hpp"
#include "piano.grid.hpp"
#include "piano.paper.hpp"

namespace {
using namespace SOUND;
namespace GRID = SOUND::VIEWS::ROLL::GRID;

constexpr Whole TIERS = GRID::TIER::DIVISION + 1;
constexpr STRING::Hot DRESSES[][TIERS] = {
  {"gridbar", "gridbeat", "griddivision"},
  {"scopebar", "scopebeat", "scopedivision"}};

}  // namespace

auto SOUND::VIEWS::ROLL::GRID::tier(const GUI::SAC::LADDER::Mark &mark)
  -> Whole {
  if (mark.opens) return TIER::BAR;
  if (mark.at < 0)
    return mark.at % Integer(PULSES) == 0 ? TIER::BEAT : TIER::DIVISION;
  return TRANSPORT::placed(Whole(mark.at)).tick == 0 ? TIER::BEAT
                                                     : TIER::DIVISION;
}

auto SOUND::VIEWS::ROLL::GRID::dress(Whole tier, Flag scoped) -> STRING::Hot {
  return ::DRESSES[Whole(scoped)][tier];
}

auto SOUND::VIEWS::ROLL::GRID::scoped() -> Flag {
  return VIEWS::LANE::GET::scoped() != nullptr;
}

auto SOUND::VIEWS::ROLL::GRID::tiers() -> Vector<Whole> {
  Vector<Whole> counts(::TIERS, 0);
  const Flag laid = papered();
  for (const GUI::SAC::LADDER::Mark &mark : dressed()) {
    const Whole at = tier(mark);
    if (!laid || at == TIER::BAR) ++counts[at];
  }
  return counts;
}
