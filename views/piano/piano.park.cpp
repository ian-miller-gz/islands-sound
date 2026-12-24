// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include <island/gui/nga.hpp>

#include "../views.split.regions.hpp"
#include "piano.internal.hpp"
#include "piano.notes.hpp"
#include "piano.paper.hpp"
#include "piano.park.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace ROWS = SOUND::VIEWS::ROLL::ROWS;

constexpr Float ORIGIN = 0.0f;

constexpr Whole HOME = 60;

VIEWS::Sided<Flag> pending;
Flag stated = false;

auto below() -> Flag { return VIEWS::document() == VIEWS::SPLIT::second(); }
VIEWS::Sided<GUI::NGA::Pan> rested;
VIEWS::Sided<Flag> owed;
VIEWS::Sided<Whole> stamped;

auto noted() -> Float {
  Float high = ROWS::OFF, low = ROWS::OFF;
  for (const ROLL::Pip &pip : ROLL::pips()) {
    const Float y = ROWS::lane(pip.pitch, pip.at);
    if (pip.stock == NONE || y == ROWS::OFF) continue;
    high = high == ROWS::OFF ? y : std::min(high, y);
    low = std::max(low, y + ROLL::STEP);
  }
  if (high != ROWS::OFF) return (high + low) * ROLL::HALF;
  const Float home = ROWS::lane(::HOME, 0);
  return home == ROWS::OFF ? ROWS::OFF : home + ROLL::STEP * ROLL::HALF;
}

}  // namespace

void SOUND::VIEWS::ROLL::park() {
  if (papered()) owe();
  ::rested() = {-margin() / scaled(), ::ORIGIN};
  ::stamped() = VIEWS::panned();
  GUI::NGA::set(document(), board().c_str(), ::rested());
  ::pending() = ::below() || !std::exchange(::stated, false);
}

void SOUND::VIEWS::ROLL::owe() { ::owed() = true; }

void SOUND::VIEWS::ROLL::rest() {
  if (!std::exchange(::owed(), false)) return;
  const Float zoom = resting();
  GUI::NGA::set(document(), board().c_str(), GUI::NGA::Zoom{zoom, zoom});
  bound();
}

void SOUND::VIEWS::ROLL::settle() {
  if (!std::exchange(::pending(), false) || papered()) return;
  const Float middle = ::noted();
  if (middle == ROWS::OFF) return;
  const Float tall = window().h;
  const Float most = std::max(::ORIGIN, SYSTEMS::GET::deep() - tall);
  const GUI::NGA::Pan pan = GUI::NGA::GET::pan(document(), board().c_str());
  if (pan.y != ::rested().y || VIEWS::panned() != ::stamped()) return;
  GUI::NGA::set(
    document(), board().c_str(),
    GUI::NGA::Pan{pan.x, std::clamp(middle - tall * HALF, ::ORIGIN, most)});
}

void SOUND::VIEWS::ROLL::scripted(Flag on) { ::stated = on; }
