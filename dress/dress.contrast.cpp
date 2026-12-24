// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "dress.colour.hpp"

namespace {

constexpr Float STEPS = 255.0f;

auto stepped(Float channel) -> Float {
  return std::round(channel * STEPS) / STEPS;
}

}  // namespace

auto SOUND::DRESS::COLOUR::exposure(Float luminance) -> Float {
  return std::log(luminance + FLARE);
}

auto SOUND::DRESS::COLOUR::over(const GFX::Color &ink, const GFX::Color &ground)
  -> GFX::Color {
  const auto laid = [&](Float one, Float two) {
    return ink.a * one + (1.0f - ink.a) * two;
  };
  return {
    laid(ink.r, ground.r), laid(ink.g, ground.g), laid(ink.b, ground.b), 1.0f};
}

auto SOUND::DRESS::COLOUR::ratio(
  const GFX::Color &ink, const GFX::Color &ground) -> Float {
  const Float one = luminance(over(ink, ground)), two = luminance(ground);
  return (std::max(one, two) + FLARE) / (std::min(one, two) + FLARE);
}

auto SOUND::DRESS::COLOUR::stepped(const GFX::Color &color) -> GFX::Color {
  return {
    ::stepped(color.r), ::stepped(color.g), ::stepped(color.b),
    ::stepped(color.a)};
}
