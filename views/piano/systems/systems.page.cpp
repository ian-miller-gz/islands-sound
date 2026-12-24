// SPDX-License-Identifier: AGPL-3.0-or-later
#include "systems.hpp"

#include <algorithm>

#include <island/gui/nga.hpp>

#include "../piano.internal.hpp"
#include "../piano.park.hpp"

namespace {
using namespace SOUND;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

constexpr Float STILL = 0.0f;

auto pan() -> GUI::NGA::Pan {
  return GUI::NGA::GET::pan(VIEWS::document(), VIEWS::ROLL::board().c_str());
}

auto holding(const Vector<SYSTEMS::System> &table, Float y)
  -> const SYSTEMS::System & {
  Whole held = 0;
  for (Whole system = 1; system < table.size(); ++system)
    if (table[system].north <= y) held = system;
  return table[held];
}

auto opened(const Vector<SYSTEMS::System> &table, Whole pulse)
  -> const SYSTEMS::System & {
  Whole held = 0;
  for (Whole system = 1; system < table.size(); ++system)
    if (table[system].first <= pulse) held = system;
  return table[held];
}

}  // namespace

auto SOUND::VIEWS::ROLL::SYSTEMS::rested(
  const Vector<System> &table, Flag papered) -> Rest {
  if (!papered) return {across(::pan().x), ::STILL};
  const Float down = ::pan().y;
  const System &held = ::holding(table, down);
  return {held.first, (down - held.north) / held.deep};
}

void SOUND::VIEWS::ROLL::SYSTEMS::rested(
  const Vector<System> &table, const Rest &rest) {
  const System &held = ::opened(table, rest.at);
  bound();
  GUI::NGA::set(
    document(), board().c_str(),
    GUI::NGA::Pan{::pan().x, held.north + rest.share * held.deep});
}

auto SOUND::VIEWS::ROLL::SYSTEMS::GET::seen() -> Seen {
  const Vector<System> &table = systems();
  const Float pan = ::pan().y;
  const System &foot = table[held(pan + window().h)];
  return {table[held(pan)].first, foot.last == NONE ? REACH : foot.last};
}
