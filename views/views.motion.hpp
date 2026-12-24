// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/gui/gui.hpp>

namespace SOUND::VIEWS::MOTION {

constexpr Float SPAN = 0.18f;

auto now() -> Float;

auto gone(Float since) -> Float;

constexpr auto between(Float from, Float to, Float share) -> Float {
  return from + (to - from) * share;
}

auto on() -> Flag;

void on(Flag moving);

void settled();

void turned(GUI::Handle page);

}  // namespace SOUND::VIEWS::MOTION
