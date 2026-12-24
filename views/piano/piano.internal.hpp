// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../score.hpp"
#include "../views.marks.hpp"
#include "../views.tools.hpp"
#include "piano.across.hpp"
#include "piano.face.hpp"
#include "piano.modes.hpp"
#include "systems/systems.hpp"

namespace SOUND::VIEWS::ROLL {

constexpr Whole HIGHEST = 127;
constexpr Whole SEMITONES = 12;
constexpr Float STEP = 16.0f;
constexpr Float TALL = 14.0f;
constexpr Float LEAST = 6.0f;
constexpr Float DEEP = Float(HIGHEST + 1) * STEP;
constexpr Float FULL = Float(HIGHEST);

constexpr auto lane(Whole pitch) -> Float {
  return pitch < HIGHEST ? Float(HIGHEST - pitch) * STEP : 0.0f;
}

constexpr auto lane(Float place) -> Whole {
  const Whole row = place <= 0.0f ? 0 : Whole(place / STEP + HALF);
  return row < HIGHEST ? HIGHEST - row : 0;
}

constexpr auto laid(Whole pulses, Whole snap) -> Whole {
  return snap == 0 ? pulses : pulses - pulses % snap;
}

auto board() -> String;
auto scaled() -> Float;

auto window() -> GUI::Extent;

constexpr Whole REACH = Whole(Float(10 * 3600) * TEMPO / 60.0f) * PULSES;
auto least() -> GUI::Extent;

auto resting() -> Float;

auto split() -> Flag;

void state(SHELL::Session &session);

auto strip() -> String;

void shed();

}  // namespace SOUND::VIEWS::ROLL
