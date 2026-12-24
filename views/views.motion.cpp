// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.motion.hpp"

#include <algorithm>
#include <common/clock.hpp>

#include "../text.hpp"
#include "views.settings.hpp"

namespace {
using namespace SOUND;

constexpr Float WHOLE = 1.0f;
constexpr STRING::Hot KEY = "motion";
constexpr STRING::Hot MOVES = "on";
constexpr STRING::Hot RESTS = "off";
constexpr STRING::Hot DOOR = "settings.motion";
constexpr STRING::Hot MOVING = "settings.motion.on";
constexpr STRING::Hot RESTING = "settings.motion.off";

Flag moving = true;

}  // namespace

auto SOUND::VIEWS::MOTION::now() -> Float { return CLOCK::GET::elapsed(); }

auto SOUND::VIEWS::MOTION::gone(Float since) -> Float {
  const Float spent = (now() - since) / SPAN;
  if (!::moving || spent < 0.0f || spent >= ::WHOLE) return ::WHOLE;
  const Float left = ::WHOLE - spent;
  return ::WHOLE - left * left;
}

auto SOUND::VIEWS::MOTION::on() -> Flag { return ::moving; }

void SOUND::VIEWS::MOTION::on(Flag moving) {
  ::moving = moving;
  KEPT::put(::KEY, moving ? ::MOVES : ::RESTS);
}

void SOUND::VIEWS::MOTION::settled() { ::moving = KEPT::get(::KEY) != ::RESTS; }

void SOUND::VIEWS::MOTION::turned(GUI::Handle page) {
  if (GUI::GET::clicked(page, ::DOOR)) on(!::moving);
  GUI::set(page, ::DOOR, GUI::Text{TEXT::get(::moving ? ::MOVING : ::RESTING)});
}
