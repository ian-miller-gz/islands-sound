// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>

namespace SOUND::COMMANDS {

auto evented(Whole stock, Whole at, const String &text) -> String;
auto unevented(Whole stock, Whole at) -> Flag;

}  // namespace SOUND::COMMANDS
