// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "dress.span.hpp"

namespace {
using namespace SOUND::DRESS;

constexpr Float NEAR = 0.002f, STEP = 0.004f;

auto near(Float value, Float least, Float most) -> Flag {
  return value >= least - ::NEAR && value <= most + ::NEAR;
}

auto grounded(GUI::Theme shade, const GFX::Color &color) -> GFX::Color {
  const Range &kept = range(shade);
  COLOUR::Polar polar = COLOUR::polar(color);
  if (
    ::near(polar.light, kept.least, kept.most) &&
    ::near(polar.chroma, 0.0f, kept.tint))
    return color;
  polar.light = std::clamp(polar.light, kept.least, kept.most);
  polar.chroma = std::min(polar.chroma, kept.tint);
  return COLOUR::color(polar);
}

auto toned(GUI::Theme shade, Main which, const GFX::Color &color)
  -> GFX::Color {
  const COLOUR::Polar polar = COLOUR::polar(color);
  const Span span = SOUND::DRESS::span(shade, which);
  const Float tone = keyed(shade, which);
  if (
    std::abs(COLOUR::luminance(color) - tone) < ::STEP &&
    ::near(polar.chroma, span.least, span.most))
    return color;
  return COLOUR::toned(
    tone, std::clamp(polar.chroma, span.least, span.most), polar.hue);
}

auto paired(GUI::Theme shade, const GFX::Color &accent) -> GFX::Color {
  const Choice &was = resting(shade);
  if (accent == was.accent) return was.highlight;
  const COLOUR::Polar lead = COLOUR::polar(was.accent),
                      second = COLOUR::polar(was.highlight),
                      polar = COLOUR::polar(accent);
  return COLOUR::toned(
    keyed(shade, Main::HIGHLIGHT), polar.chroma * second.chroma / lead.chroma,
    polar.hue + second.hue - lead.hue);
}

}  // namespace

auto SOUND::DRESS::settled(GUI::Theme shade, const Choice &choice) -> Choice {
  Choice held = choice;
  held.ground = ::grounded(shade, choice.ground);
  held.accent = ::toned(shade, Main::ACCENT, choice.accent);
  held.highlight = choice.paired
                     ? ::toned(shade, Main::HIGHLIGHT, choice.highlight)
                     : ::paired(shade, held.accent);
  return held;
}
