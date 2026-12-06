// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>

#include "../history.hpp"

namespace SOUND::COMMANDS {

namespace CHANGE {

auto channelled(const Change &change) -> String;

auto channelled(const Change &change, const String &value) -> Flag;

}  // namespace CHANGE

auto channel(Whole track, Whole lane, const String &value) -> Flag;

void channel(SHELL::Session &session);

void mirror(Whole track, const String &root);

void mirror(const String &root);

}  // namespace SOUND::COMMANDS
