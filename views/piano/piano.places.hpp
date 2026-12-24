// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <limits>

#include <island/gui/gui.hpp>

namespace SOUND::VIEWS::ROLL::STAFF {

constexpr Integer TOP = -12, FOOT = 13, STRAYS = 14;
constexpr Integer NOWHERE = std::numeric_limits<Integer>::min();
constexpr Integer LINES[] = {0, 2, 4, 6, 8};

constexpr Integer REFERENCE = 38;

auto placed(Whole pitch) -> Integer;

auto stepped(Whole pitch, Integer by) -> Whole;

auto top() -> Integer;

auto foot() -> Integer;

auto lane(Whole pitch, Whole at) -> Float;

auto pitch(Float y, Whole at) -> Whole;

auto deep() -> Float;

auto spanned() -> GUI::Extent;

}  // namespace SOUND::VIEWS::ROLL::STAFF
