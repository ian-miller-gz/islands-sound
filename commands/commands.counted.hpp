// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>

namespace SOUND::COMMANDS {

auto counted(const String &token) -> Whole;

auto numbered(SHELL::Session &session, Whole first, Whole seats = 1) -> Flag;

}  // namespace SOUND::COMMANDS
