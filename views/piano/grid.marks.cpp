// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include <island/gui/ladder.hpp>
#include <island/gui/nga.hpp>

#include "../../transport.hpp"
#include "piano.grid.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot STEM = "grid";
constexpr Float CROWD = 20.0f;
constexpr Whole COARSER = 2;
constexpr Whole GRAIN = PULSES / VIEWS::ROLL::GRID::DIVISIONS;

}  // namespace

auto SOUND::VIEWS::ROLL::GRID::span() -> Whole {
  return GUI::SAC::LADDER::climb(
    ::GRAIN, ::COARSER, VIEWS::ROLL::scaled() / Float(VIEWS::ROLL::GRAIN),
    ::CROWD, VIEWS::ROLL::window().w * Float(VIEWS::ROLL::GRAIN));
}

auto SOUND::VIEWS::ROLL::GRID::dressed() -> Vector<GUI::SAC::LADDER::Mark> {
  const Float grain = Float(VIEWS::ROLL::GRAIN);
  const Float west =
    GUI::NGA::GET::pan(VIEWS::document(), VIEWS::ROLL::board().c_str()).x;
  return VIEWS::dressed(
    VIEWS::ROLL::sections(), {::GRAIN}, ::COARSER,
    VIEWS::ROLL::scaled() / grain, ::CROWD, west * grain,
    VIEWS::ROLL::window().w * grain);
}

auto SOUND::VIEWS::ROLL::GRID::lit() -> Whole { return pool().lit; }

auto SOUND::VIEWS::ROLL::GRID::hair() -> Float {
  return pool().stood == 0
           ? 0.0f
           : GUI::GET::measured(VIEWS::document(), named(0).c_str()).w;
}

auto SOUND::VIEWS::ROLL::GRID::named(Whole at) -> String {
  return std::format("{}.{}.{}", board(), ::STEM, at);
}
