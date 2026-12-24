// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../transport.hpp"
#include "../views.changes.hpp"

namespace SOUND::VIEWS::ROLL {

auto tape() -> VIEWS::CHANGES::Tape;

void ruler();
void ruler(SHELL::Session &session);

auto sections() -> Vector<TRANSPORT::Section>;
auto opening() -> TRANSPORT::Section;

void cycle(SHELL::Session &session);

namespace SHED {
void ruler();
void cycle();
}  // namespace SHED

}  // namespace SOUND::VIEWS::ROLL
