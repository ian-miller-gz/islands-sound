// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace SOUND::VIEWS::TOLD {

constexpr Whole LONGEST = 76;

void say(const String &lines);

void frame();

auto astray() -> String;

auto awaited() -> Flag;

void keys();

auto stated() -> String;

}  // namespace SOUND::VIEWS::TOLD
