// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../commands.hpp"

namespace SOUND::COMMANDS::DIAL {

constexpr STRING::Hot ABSENT = "no such parameter";

auto parameter(const Vector<String> &arguments) -> Whole;

}  // namespace SOUND::COMMANDS::DIAL
