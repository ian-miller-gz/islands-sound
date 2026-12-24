// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../constants.hpp"
#include "../../score.hpp"
#include "../views.axis.hpp"
#include "../views.hpp"
#include "../views.marks.hpp"
#include "../views.tools.hpp"

namespace SOUND::VIEWS::ARRANGEMENT {

constexpr Whole GRAIN = 480;

constexpr Float GUTTER = 160.0f;

constexpr Float INSET = 6.0f;
constexpr Float PAD = 2.0f;
constexpr Float NAMED = GUTTER - INSET * 2.0f;

constexpr Float TITLE = 28.0f;

constexpr Float RAISED = 1.0f;

constexpr Float CREST = 5.0f;

auto gutter(Float across) -> Flag;

constexpr Whole REACH = Whole(10) * 60 * RATE;

constexpr Float HAIR = 0.5f;

auto board() -> String;

auto axis() -> VIEWS::Axis;

auto scaled() -> Float;
void remember();
auto regrow() -> Flag;

auto strip() -> String;

constexpr auto across(Whole frames) -> Float {
  return AXIS::across(frames, GRAIN);
}

constexpr auto framed(Float across) -> Whole {
  return AXIS::framed(across, GRAIN);
}

auto window() -> Float;

auto seen() -> Span;

auto least() -> GUI::Extent;

auto most() -> GUI::Extent;

auto deep() -> Float;

auto aboard(const GUI::Position &at) -> GUI::Position;

void shed();

}  // namespace SOUND::VIEWS::ARRANGEMENT
