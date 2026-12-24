// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../views.keys.hpp"
#include "arrangement.internal.hpp"
#include "stroke.internal.hpp"

namespace {
using namespace SOUND;

constexpr Float STIRRED = 3.0f;

VIEWS::Sided<Flag> dropped;

auto pulled(const GUI::SAC::STROKE::Gesture &gesture) -> Flag {
  const Float across = std::abs(gesture.to.at.x - gesture.from.at.x);
  const Float down = std::abs(gesture.to.at.y - gesture.from.at.y);
  return std::max(across * VIEWS::ARRANGEMENT::scaled(), down) >= ::STIRRED;
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::stroke() -> GUI::SAC::STROKE::Gesture {
  GUI::SAC::STROKE::Gesture gesture = VIEWS::GET::gesture();
  if (!gesture.standing && !gesture.closed) ::dropped() = false;
  if (::dropped()) return {};
  gesture.dragged = ::pulled(gesture);
  return gesture;
}

auto SOUND::VIEWS::ARRANGEMENT::abandoned() -> Flag {
  if (!stroke().standing || !VIEWS::escaped()) return false;
  ::dropped() = true;
  return true;
}
