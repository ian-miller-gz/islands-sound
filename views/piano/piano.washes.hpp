// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>

namespace SOUND::VIEWS::ROLL {

void range();
void range(SHELL::Session &session);

constexpr Float LIT = 0.5f, CREST = 1.0f;
constexpr Float RULED = 0.25f, BEDDED = 0.125f;

constexpr Float SHADE = 3.25f, OVER = 3.5f;

void shade();

namespace SHED {
void shade();
void range();
}  // namespace SHED

}  // namespace SOUND::VIEWS::ROLL
