// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../commands.hpp"

namespace SOUND::COMMANDS::QUIET {

auto act(const String &node, Flag on) -> Flag;

void restore();

void forget(const String &node);

void forget();

}  // namespace SOUND::COMMANDS::QUIET
