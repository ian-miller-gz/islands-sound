// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "dress.scale.hpp"

namespace {
using namespace SOUND::DRESS;

constexpr STRING::Hot MAPPED[] = {"spectrum"};
constexpr Float DAYLIGHT = 0.2f, NIGHTFALL = 0.6f;
constexpr Float COLOURLESS = 0.002f;
constexpr Float BRIM = 1.0f;

auto turn(const GFX::Color &was, const GFX::Color &now) -> Turn {
  const COLOUR::Polar from = COLOUR::polar(was), to = COLOUR::polar(now);
  const Float hue =
    to.chroma > ::COLOURLESS ? COLOUR::turned(to.hue - from.hue) : 0.0f;
  return {hue, to.chroma / from.chroma};
}

auto held(const Scale &scale, Float far, Flag fixed) -> Float {
  if (far <= 0.0f) return 1.0f + far / std::abs(scale.end - scale.start);
  if (fixed && !(scale.day && scale.toward)) return 0.0f;
  if (scale.day && scale.toward) return 1.0f;
  return std::max(0.0f, 1.0f - far / (scale.day ? ::DAYLIGHT : ::NIGHTFALL));
}

}  // namespace

auto SOUND::DRESS::scaled(GUI::Theme shade, const Choice &choice) -> Scale {
  const Choice &was = resting(shade);
  Scale scale;
  scale.day = shade == GUI::LIGHT;
  scale.was = was.ground;
  scale.now = choice.ground;
  scale.from = COLOUR::polar(was.ground);
  scale.to = COLOUR::polar(choice.ground);
  scale.start = COLOUR::exposure(COLOUR::luminance(was.ground));
  scale.shift =
    COLOUR::exposure(COLOUR::luminance(choice.ground)) - scale.start;
  scale.end = COLOUR::exposure(scale.day ? ::BRIM : 0.0f);
  scale.toward = scale.day ? scale.shift < 0.0f : scale.shift > 0.0f;
  scale.ground = ::turn(was.ground, choice.ground);
  scale.accent = ::turn(was.accent, choice.accent);
  scale.highlight =
    choice.paired ? ::turn(was.highlight, choice.highlight) : scale.accent;
  return scale;
}

auto SOUND::DRESS::tone(const Scale &scale, const Row &row) -> Float {
  const Float own = COLOUR::exposure(COLOUR::luminance(row.color));
  const Float far = scale.day ? scale.start - own : own - scale.start;
  const Flag fixed = row.role == Role::FIXED || stemmed(row.style, ::MAPPED);
  const Float shift = scale.shift * ::held(scale, far, fixed);
  return std::clamp(std::exp(own + shift) - COLOUR::FLARE, 0.0f, 1.0f);
}
