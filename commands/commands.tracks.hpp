// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../history.hpp"

namespace SOUND::COMMANDS {

void route(const String &root);

auto made(const String &name, Flag routed) -> Whole;
auto grown(Whole track, Whole kind) -> Whole;

auto claimed(const String &root) -> Graph;

auto laning(Whole track, Whole lane) -> Laning;

}  // namespace SOUND::COMMANDS
