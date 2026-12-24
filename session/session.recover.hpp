// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace SOUND::SESSION {

constexpr STRING::Hot RECOVERY = "recovery";
constexpr STRING::Hot APART = "\t";
constexpr STRING::Hot RUNNING = "\n";

auto keyed(const String &name) -> String;

auto owned(const String &name) -> String;

}  // namespace SOUND::SESSION
