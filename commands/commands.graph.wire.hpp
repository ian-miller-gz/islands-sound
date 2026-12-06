// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../graph.hpp"

namespace SOUND::COMMANDS {

auto wired(STRING::Hot head, const Wire &wire) -> String;
auto seated(const String &name) -> String;
auto covered(const String &node) -> Graph;

}  // namespace SOUND::COMMANDS
