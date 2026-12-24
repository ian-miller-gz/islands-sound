// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>

namespace SOUND::VIEWS::ROLL {

void chase();

void head();
void head(SHELL::Session &session);

namespace SHED {
void head();
}  // namespace SHED

}  // namespace SOUND::VIEWS::ROLL
