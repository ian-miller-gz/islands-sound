// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/graphics.hpp>

namespace SOUND::VIEWS::DEVELOPER {

struct Shade {
  Float hue = 0.0f, saturation = 0.0f, lightness = 0.0f, opacity = 0.0f;
};

auto read(const String &run, GFX::Color &colour) -> Flag;

auto shaded(const GFX::Color &colour) -> Shade;

auto spelled(const Shade &shade) -> String;

}  // namespace SOUND::VIEWS::DEVELOPER
