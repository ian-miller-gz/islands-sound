// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include <algorithm>

#include "piano.bench.hpp"
#include "piano.easel.hpp"
#include "piano.pips.hpp"
#include "sheet/sheet.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

auto settled(Whole pulse, Whole span) -> Whole {
  const SHEET::Bar &bar = SHEET::GET::sheet().bars[SHEET::barring(pulse)];
  const Whole step = (pulse + span / 2) / span;
  const Whole last = (bar.at + bar.length - 1) / span;
  return std::min(step, last);
}

auto seated(const SYSTEMS::System &row, Float y) -> Integer {
  return SHEET::CEILING +
         Integer(std::floor((y - row.top) / (ROLL::STEP * row.size)));
}

}  // namespace

auto SOUND::VIEWS::ROLL::EASEL::paged(GUI::Position point) -> Cell {
  const SYSTEMS::System &row =
    SYSTEMS::GET::systems()[SYSTEMS::GET::held(point.y)];
  const Whole span = grained();
  const Whole pulse =
    SYSTEMS::timed({point.x - HALF * SPACE * row.size, point.y});
  const Whole at = ::settled(pulse, span);
  const Whole found =
    GET::pitched() ? SHEET::struck(::seated(row, point.y), at * span) : NONE;
  const Whole pitch = found != NONE ? found : SYSTEMS::pitched(point);
  return {Integer(at), Integer(pitch)};
}
