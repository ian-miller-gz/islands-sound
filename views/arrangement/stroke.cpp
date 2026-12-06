// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.keys.hpp"
#include "arrangement.internal.hpp"

namespace {
using namespace SOUND;

VIEWS::Sided<Flag> dropped;

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::stroke() -> GUI::SAC::STROKE::Gesture {
  const GUI::SAC::STROKE::Gesture gesture = VIEWS::GET::gesture();
  if (!gesture.standing && !gesture.closed) ::dropped() = false;
  return ::dropped() ? GUI::SAC::STROKE::Gesture{} : gesture;
}

auto SOUND::VIEWS::ARRANGEMENT::abandoned() -> Flag {
  if (!stroke().standing || !VIEWS::escaped()) return false;
  ::dropped() = true;
  return true;
}
