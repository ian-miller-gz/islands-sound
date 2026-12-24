// SPDX-License-Identifier: AGPL-3.0-or-later
#include "systems.hpp"

#include <algorithm>
#include <cmath>

#include "../piano.rows.hpp"
#include "../sheet/sheet.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

auto holding(const Vector<SYSTEMS::System> &table, Whole pulses) -> Whole {
  const auto next =
    std::ranges::upper_bound(table, pulses, {}, &SYSTEMS::System::first);
  return next == table.begin() ? 0 : Whole(next - table.begin()) - 1;
}

auto row(Whole system) -> const SHEET::Row & {
  return SHEET::GET::sheet().rows[system];
}

auto rowed(const SYSTEMS::System &one, Float y) -> Integer {
  return Integer(std::floor((y - one.top) / (ROLL::STEP * one.size)));
}

auto closing(const SYSTEMS::System &one, Whole to) -> Whole {
  return one.last == NONE ? to : std::min(to, one.last);
}

}  // namespace

auto SOUND::VIEWS::ROLL::SYSTEMS::placed(Whole pulses) -> Place {
  const Vector<System> &table = GET::systems();
  if (!GET::wrapped()) return {0, across(pulses), table.front().top};
  const Whole held = ::holding(table, pulses);
  return {
    held, SHEET::along(::row(held), pulses), table[held].top, table[held].size};
}

auto SOUND::VIEWS::ROLL::SYSTEMS::timed(GUI::Position point) -> Whole {
  if (!GET::wrapped()) return across(point.x);
  return SHEET::timed(::row(GET::held(point.y)), point.x);
}

auto SOUND::VIEWS::ROLL::SYSTEMS::edged(Whole system, Whole pulses) -> Float {
  if (!GET::wrapped()) return across(pulses);
  return SHEET::edged(::row(system), pulses);
}

auto SOUND::VIEWS::ROLL::SYSTEMS::bounded(GUI::Position point) -> Whole {
  if (!GET::wrapped()) return across(point.x);
  return SHEET::bounded(::row(GET::held(point.y)), point.x);
}

auto SOUND::VIEWS::ROLL::SYSTEMS::pitched(GUI::Position point) -> Whole {
  const System &one = GET::systems()[GET::held(point.y)];
  return ROWS::pitch(Float(::rowed(one, point.y)) * STEP, timed(point));
}

auto SOUND::VIEWS::ROLL::SYSTEMS::travelled(
  GUI::Position from, GUI::Position to) -> Travel {
  const Vector<System> &table = GET::systems();
  const System &left = table[GET::held(from.y)],
               &landed = table[GET::held(to.y)];
  return {
    Integer(timed(to)) - Integer(timed(from)),
    ::rowed(landed, to.y) - ::rowed(left, from.y)};
}

auto SOUND::VIEWS::ROLL::SYSTEMS::cut(Whole from, Whole to) -> Vector<Piece> {
  const Vector<System> &table = GET::systems();
  Vector<Piece> pieces;
  for (Whole system = ::holding(table, from); system < table.size(); ++system) {
    const System &one = table[system];
    if (one.first >= to && system != 0) break;
    const Whole opens = std::max(from, one.first);
    const Whole closes = ::closing(one, to);
    if (opens >= closes) continue;
    pieces.push_back(
      {system, edged(system, opens), edged(system, closes), one.north,
       one.deep});
  }
  if (!pieces.empty()) return pieces;
  const Whole held = ::holding(table, from);
  const Float x = edged(held, from);
  return {{held, x, x, table[held].north, table[held].deep}};
}
