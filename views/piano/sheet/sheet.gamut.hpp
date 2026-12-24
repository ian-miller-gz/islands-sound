// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

#include "../../../score.hpp"
#include "../piano.staff.hpp"

namespace SOUND::VIEWS::ROLL::SHEET {

constexpr Whole LETTERS = 7;

struct Gamut {
  Integer fifths = 0;
  Integer worn[LETTERS] = {};
  Integer place[128] = {}, bent[128] = {};
};

auto gamut(const Key &key) -> const Gamut &;

auto natural(const Key &key, Integer place) -> Whole;

auto worn(const Gamut &gamut, Integer place) -> Integer;

auto fifths(const Key &key) -> Integer;

auto signature(Whole nth, Flag flat) -> Integer;

}  // namespace SOUND::VIEWS::ROLL::SHEET
