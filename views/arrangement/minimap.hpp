// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>

#include "../../score.hpp"

namespace SOUND::VIEWS::ARRANGEMENT {

auto map() -> String;

constexpr Float RATIO = 0.1f;

auto stride() -> Float;

void minimap();
void minimap(SHELL::Session &session);

void slider();

}  // namespace SOUND::VIEWS::ARRANGEMENT

namespace SOUND::VIEWS::ARRANGEMENT::MINIMAP {

auto inks() -> const Vector<Whole> &;

auto width() -> Float;

auto writes() -> Whole;

void lines(Flag fresh);

}  // namespace SOUND::VIEWS::ARRANGEMENT::MINIMAP
