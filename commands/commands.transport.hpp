// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>

namespace SOUND::COMMANDS {

void loops(SHELL::Session &session);

struct Asked {
  Whole words = 0, at = 0;
  Flag placed = false, off = false;
};

auto asked(const SHELL::Session &session) -> Asked;

}  // namespace SOUND::COMMANDS
