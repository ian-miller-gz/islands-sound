// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../commands.hpp"
#include "../history.hpp"

namespace SOUND::COMMANDS {

namespace CHANGE {

auto coloured(const Change &change) -> String;
auto coloured(const Change &change, const String &value) -> Flag;

}  // namespace CHANGE

auto coloured(Whole track, Whole colour) -> Flag;

void colour(SHELL::Session &session);

}  // namespace SOUND::COMMANDS
