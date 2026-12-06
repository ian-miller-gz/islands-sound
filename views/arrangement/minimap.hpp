// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../score.hpp"

namespace SOUND::VIEWS::ARRANGEMENT::MINIMAP {

auto inks() -> const Vector<Whole> &;

auto width() -> Float;

auto writes() -> Whole;

void lines(Flag fresh);

}  // namespace SOUND::VIEWS::ARRANGEMENT::MINIMAP
