// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace SOUND::VIEWS::TOLD {

void say(const String &lines);

void frame();

auto awaited() -> Flag;

void keys();

auto stated() -> String;

}  // namespace SOUND::VIEWS::TOLD
