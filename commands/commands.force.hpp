// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>

#include "../history.hpp"

namespace SOUND::COMMANDS {

namespace CHANGE {

auto forced(const Change &change) -> String;

auto forced(const Change &change, const String &value) -> Flag;

}  // namespace CHANGE

auto forced(Whole track, Whole lane, const Force &force) -> Flag;

void force(SHELL::Session &session);

}  // namespace SOUND::COMMANDS
