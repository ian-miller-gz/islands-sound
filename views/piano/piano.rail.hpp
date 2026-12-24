// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>

namespace SOUND::VIEWS::ROLL {

void rail();
void rail(SHELL::Session &session);
void dressed(SHELL::Session &session);

constexpr Float RAILED = 52.0f;

namespace SHED {
void rail();
}  // namespace SHED

}  // namespace SOUND::VIEWS::ROLL
