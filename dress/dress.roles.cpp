// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "dress.sheet.hpp"

namespace {
using namespace SOUND::DRESS;

constexpr STRING::Hot PLAIN[] = {
  "paneltitle", "spectrum", "palette", "waveline"};
constexpr STRING::Hot TINTED[] = {"node", "panel", "scope"};
constexpr STRING::Hot HUED[] = {
  "open", "onset", "stretched", "wave", "meterhot"};
constexpr STRING::Hot CHOSEN[] = {
  "pointchosen", "cycle", "selected", "dimmed", "loose"};
constexpr STRING::Hot FLAGGED = "cycleflag";
constexpr STRING::Hot TONIC = "keytonic";

struct Pressed {
  STRING::Hot style, key;
};
constexpr Pressed PRESSED[] = {
  {"place", PRESS},
  {"entry", PRESS},
  {"paper", HOVER},
  {"typed", HOVER},
  {"fadercap", PRESS}};

constexpr Float GREY = 0.012f, SOFT = 0.075f;
constexpr Float WARM = 45.0f, GOLD = 82.0f, OLIVE = 105.0f;

auto within(Float hue, Float least, Float most) -> Flag {
  const Float held = hue < 0.0f ? hue + 360.0f : hue;
  return held >= least && held < most;
}

auto filled(const String &key) -> Flag {
  return key == FILL || key == HOVER || key == PRESS;
}

auto chosen(const String &style, const String &key) -> Flag {
  if (key == EDGE || style == FLAGGED) return false;
  const auto pressed = [&](const Pressed &one) {
    return style == one.style && key == one.key;
  };
  return stemmed(style, CHOSEN) || std::ranges::any_of(PRESSED, pressed);
}

auto told(const COLOUR::Polar &polar) -> Role {
  if (polar.chroma >= SOFT && within(polar.hue, WARM, GOLD))
    return Role::ACCENT;
  if (polar.chroma < GREY) return Role::NEUTRAL;
  const Flag brown = polar.chroma < SOFT && within(polar.hue, WARM, OLIVE);
  return brown ? Role::NEUTRAL : Role::FIXED;
}

}  // namespace

auto SOUND::DRESS::stemmed(
  const String &name, std::span<const STRING::Hot> stems) -> Flag {
  return std::ranges::any_of(
    stems, [&](STRING::Hot stem) { return name.starts_with(stem); });
}

auto SOUND::DRESS::role(
  const String &style, const String &key, const COLOUR::Polar &polar) -> Role {
  if (stemmed(style, PLAIN)) return Role::NEUTRAL;
  if (stemmed(style, TINTED) && ::filled(key)) return Role::TINT;
  if (::chosen(style, key)) return Role::HIGHLIGHT;
  if (style == TONIC) return Role::ACCENT;
  if (stemmed(style, HUED)) return Role::FIXED;
  return ::told(polar);
}
