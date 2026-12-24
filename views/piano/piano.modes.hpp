// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace SOUND::VIEWS::ROLL {

constexpr Whole TONAL = 0;
constexpr Whole PERCUSSION = 1;

auto papered() -> Flag;

namespace PRESENTATION {
constexpr Whole GRID = 0, STAFF = 1;
}  // namespace PRESENTATION

namespace MODE {

constexpr Whole SELECT = 0, DRAW = 1, EDIT = 2;

auto held() -> Whole;

auto editing() -> Flag;

void take(Whole mode);

void leave();

}  // namespace MODE

auto pin(Flag on) -> Flag;

void turned(Flag changed);

void drawn(Whole drawing);

void swapped(Whole drawing);

namespace GET {

auto turn() -> Whole;

auto ground() -> Whole;

auto gathering() -> Whole;

auto drawing() -> Whole;

auto notation() -> Whole;

auto presentation() -> Whole;

auto staffed() -> Flag;
auto pitched() -> Flag;

}  // namespace GET

}  // namespace SOUND::VIEWS::ROLL
