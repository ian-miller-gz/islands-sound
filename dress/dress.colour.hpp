// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/graphics/color.hpp>

namespace SOUND::DRESS::COLOUR {

struct Polar {
  Float light = 0.0f, chroma = 0.0f, hue = 0.0f;
};

constexpr Float FLARE = 0.05f;

auto turned(Float degrees) -> Float;

auto polar(const GFX::Color &color) -> Polar;

auto color(const Polar &polar) -> GFX::Color;

auto toned(Float luminance, Float chroma, Float hue) -> GFX::Color;

auto luminance(const GFX::Color &color) -> Float;

auto exposure(Float luminance) -> Float;

auto over(const GFX::Color &ink, const GFX::Color &ground) -> GFX::Color;

auto ratio(const GFX::Color &ink, const GFX::Color &ground) -> Float;

auto stepped(const GFX::Color &color) -> GFX::Color;

}  // namespace SOUND::DRESS::COLOUR
