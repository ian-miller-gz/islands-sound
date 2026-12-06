// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>

#include "../history.hpp"

namespace SOUND::COMMANDS {

namespace CHANGE {

auto grouped(const Change &change) -> String;

auto grouped(const Change &change, const String &value) -> Flag;

}  // namespace CHANGE

auto grouped(const String &node, const String &value) -> Flag;

auto grouped(const String &node, Whole channel) -> Flag;

void group(SHELL::Session &session);

}  // namespace SOUND::COMMANDS
