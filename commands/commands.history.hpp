// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>

#include "../history.hpp"

namespace SOUND::COMMANDS {

auto lined(Whole index, const Edit &edit) -> String;

void rowed(const Edit &edit, Flag standing);

void rewrote(const Edit &edit, Flag back);

auto berthed(const String &page) -> Vector<Change>;

auto shedding() -> Edit &;
void rehanded(const Edit &taken, Flag back);
void rewired(SHELL::Session &session, const Edit &edit, Flag back, Edit &shed);

auto walked(SHELL::Session &session, Flag back) -> String;

}  // namespace SOUND::COMMANDS
