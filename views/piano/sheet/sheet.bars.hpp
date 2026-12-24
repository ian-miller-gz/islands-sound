// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "sheet.types.hpp"

namespace SOUND::VIEWS::ROLL::SHEET {

auto compound(Whole numerator, Whole denominator) -> Flag;

auto held(const Vector<Bar> &bars, Whole at) -> Whole;

auto lined(const Vector<Bar> &bars, Whole at, Whole step) -> Whole;
auto ahead(const Vector<Bar> &bars, Whole at, Whole step) -> Whole;

auto alike(const Key &one, const Key &two) -> Flag;

auto standing(const Bar &bar, Whole at) -> const Key &;
auto closing(const Bar &bar) -> const Key &;

auto lettered(const Key &was, const Key &now) -> Float;

}  // namespace SOUND::VIEWS::ROLL::SHEET
