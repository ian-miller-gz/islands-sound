// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../commands.hpp"

namespace SOUND::COMMANDS {

constexpr STRING::Hot ACT = "act";

auto act(const String &line) -> Vector<String>;
void act(SHELL::Session &session);

}  // namespace SOUND::COMMANDS
