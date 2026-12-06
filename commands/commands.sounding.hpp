// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>

#include "../control.hpp"
#include "../history.hpp"

namespace SOUND::COMMANDS {

void sounding(SHELL::Session &session);

auto sounded(const Address &address) -> CONTROL::Sounded;

void overrule(const String &node, Whole parameter);

void released();

void released(const Address &address);

}  // namespace SOUND::COMMANDS
