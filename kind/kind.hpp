// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace SOUND::KIND {

enum : Whole { AUDIO, NOTES, CONTROL, PROGRAM, LOGIC, DATA };

constexpr Whole CHANNELS = 16;

auto channelled(Whole kind) -> Flag;

}  // namespace SOUND::KIND
