// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "levels.internal.hpp"

namespace {
using namespace SOUND;
namespace LEVELS = SOUND::VIEWS::LEVELS;

constexpr Float STILL = 0.01f;

VIEWS::Sided<Map<String, Float>> stood;

auto down(const LEVELS::Fader &fader, const Address &address, Float value)
  -> Float {
  const AUDIO::PLUGIN::Control range = LEVELS::described(address);
  const Float span = range.most - range.least;
  return span <= 0.0f ? 0.0f : fader.run * (range.most - value) / span;
}

auto fetched(const LEVELS::Fader &fader, const Address &address, Float down)
  -> Float {
  const AUDIO::PLUGIN::Control range = LEVELS::described(address);
  return range.most - down / fader.run * (range.most - range.least);
}

auto carried(GUI::Handle page, const String &cap) -> Flag {
  const auto held = ::stood().find(cap);
  if (
    held == ::stood().end() ||
    (!GUI::GET::held(page) && !GUI::GET::moved(page, cap.c_str())))
    return false;
  const Float now = GUI::GET::position(page, cap.c_str()).y;
  return std::abs(now - held->second) > ::STILL;
}

}  // namespace

void SOUND::VIEWS::LEVELS::fader(
  GUI::Handle page, const Fader &fader, const Address &address) {
  const STRING::Hot cap = fader.cap.c_str();
  if (fader.run <= 0.0f) return;
  offer(fader.cap, address, fader.typed);
  if (GUI::GET::activated(page, cap))
    put(address, described(address).resting);
  else if (::carried(page, fader.cap))
    turn(address, ::fetched(fader, address, GUI::GET::position(page, cap).y));
  const Float at = ::down(fader, address, value(address));
  const GUI::Position stands = GUI::GET::position(page, cap);
  if (std::abs(stands.y - at) > ::STILL)
    GUI::set(page, cap, GUI::Position{stands.x, at});
  ::stood()[fader.cap] = GUI::GET::position(page, cap).y;
}
