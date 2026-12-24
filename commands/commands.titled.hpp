// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace SOUND::COMMANDS {

auto given(const String &name) -> Flag;

auto called(const String &name, Whole kind) -> String;
auto called(const String &name, Whole kind, const String &drives) -> String;

auto titled(Whole track, Whole lane) -> String;

}  // namespace SOUND::COMMANDS
