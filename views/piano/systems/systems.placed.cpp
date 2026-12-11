// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../piano.internal.hpp"
#include "../piano.rows.hpp"
#include "systems.hpp"

namespace {
using namespace SOUND;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

auto holding(const Vector<SYSTEMS::System> &table, Whole pulses) -> Whole {
  Whole held = 0;
  for (Whole system = 1; system < table.size(); ++system)
    if (table[system].first <= pulses) held = system;
  return held;
}

auto closing(const SYSTEMS::System &one, Whole to) -> Whole {
  return one.last == NONE ? to : std::min(to, one.last);
}

}  // namespace

auto SOUND::VIEWS::ROLL::SYSTEMS::placed(Whole pulses) -> Place {
  const Vector<System> &table = GET::systems();
  const Whole held = ::holding(table, pulses);
  return {held, across(pulses - table[held].first), table[held].top};
}

auto SOUND::VIEWS::ROLL::SYSTEMS::timed(GUI::Position point) -> Whole {
  const System &one = GET::systems()[GET::held(point.y)];
  return across(point.x) + one.first;
}

auto SOUND::VIEWS::ROLL::SYSTEMS::unwrapped(GUI::Position point)
  -> GUI::Position {
  const System &one = GET::systems()[GET::held(point.y)];
  return {point.x + across(one.first), point.y - one.top};
}

auto SOUND::VIEWS::ROLL::SYSTEMS::pitched(GUI::Position point) -> Whole {
  const Float row = std::floor(unwrapped(point).y / STEP) * STEP;
  return ROWS::pitch(row, timed(point));
}

auto SOUND::VIEWS::ROLL::SYSTEMS::cut(Whole from, Whole to) -> Vector<Piece> {
  const Vector<System> &table = GET::systems();
  Vector<Piece> pieces;
  for (Whole system = 0; system < table.size(); ++system) {
    const System &one = table[system];
    const Whole opens = std::max(from, one.first);
    const Whole closes = ::closing(one, to);
    if (opens >= closes) continue;
    pieces.push_back(
      {system, across(opens - one.first), across(closes - one.first), one.top});
  }
  if (!pieces.empty()) return pieces;
  const Place at = placed(from);
  return {{at.system, at.x, at.x, at.y}};
}
