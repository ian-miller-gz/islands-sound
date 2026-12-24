// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/ladder.hpp>

#include "piano.internal.hpp"

namespace SOUND::VIEWS::ROLL {

void grid();
void grid(SHELL::Session &session);

namespace SHED {
void grid();
}  // namespace SHED

}  // namespace SOUND::VIEWS::ROLL

namespace SOUND::VIEWS::ROLL::GRID {

constexpr Whole DIVISIONS = 4;

namespace TIER {
constexpr Whole BAR = 0;
constexpr Whole BEAT = 1;
constexpr Whole DIVISION = 2;
}  // namespace TIER

auto span() -> Whole;

auto dressed() -> Vector<GUI::SAC::LADDER::Mark>;

auto lit() -> Whole;

auto hair() -> Float;

auto named(Whole at) -> String;

auto pool() -> const VIEWS::Pool &;

auto tier(const GUI::SAC::LADDER::Mark &mark) -> Whole;

auto dress(Whole tier, Flag scoped) -> STRING::Hot;

auto scoped() -> Flag;

auto tiers() -> Vector<Whole>;

}  // namespace SOUND::VIEWS::ROLL::GRID
