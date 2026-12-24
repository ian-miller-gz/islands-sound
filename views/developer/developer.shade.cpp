// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <charconv>
#include <cmath>
#include <format>

#include "developer.shade.hpp"

namespace {
using namespace SOUND;

constexpr Float WHOLE = 100.0f, TURN = 360.0f, SIXTH = 60.0f, FULL = 255.0f;
constexpr Float HALF = 2.0f, SIDES = 6.0f;
constexpr Whole CHANNELS = 4, PAIR = 2, LENGTH = 1 + CHANNELS * PAIR;
constexpr int BASE = 16;
constexpr Char HASH = '#';

auto hued(const GFX::Color &colour, Float most, Float spread) -> Float {
  if (spread <= 0.0f) return 0.0f;
  Float sixth = 0.0f;
  if (most == colour.r)
    sixth = std::fmod((colour.g - colour.b) / spread + SIDES, SIDES);
  else if (most == colour.g)
    sixth = (colour.b - colour.r) / spread + 2.0f;
  else
    sixth = (colour.r - colour.g) / spread + 4.0f;
  return sixth * SIXTH;
}

auto channel(Float at, Float light, Float chroma) -> Whole {
  const Float place = std::fmod(at + SIDES, SIDES);
  const Float ramp = std::clamp(std::abs(place - 3.0f) - 1.0f, 0.0f, 1.0f);
  const Float value = light + chroma * (ramp - 1.0f / HALF);
  return Whole(std::lround(std::clamp(value, 0.0f, 1.0f) * FULL));
}

}  // namespace

auto SOUND::VIEWS::DEVELOPER::read(const String &run, GFX::Color &colour)
  -> Flag {
  if (run.size() != ::LENGTH || run.front() != ::HASH) return false;
  Float *channels[] = {&colour.r, &colour.g, &colour.b, &colour.a};
  for (Whole at = 0; at < ::CHANNELS; ++at) {
    const char *from = run.data() + 1 + at * ::PAIR;
    unsigned value = 0;
    const auto [last, fault] =
      std::from_chars(from, from + ::PAIR, value, ::BASE);
    if (fault != std::errc() || last != from + ::PAIR) return false;
    *channels[at] = Float(value) / ::FULL;
  }
  return true;
}

auto SOUND::VIEWS::DEVELOPER::shaded(const GFX::Color &colour) -> Shade {
  const Float most = std::max({colour.r, colour.g, colour.b});
  const Float least = std::min({colour.r, colour.g, colour.b});
  const Float light = (most + least) / ::HALF, spread = most - least;
  const Float room = 1.0f - std::abs(::HALF * light - 1.0f);
  return {
    .hue = ::hued(colour, most, spread),
    .saturation = room > 0.0f ? spread / room * ::WHOLE : 0.0f,
    .lightness = light * ::WHOLE,
    .opacity = colour.a * ::WHOLE};
}

auto SOUND::VIEWS::DEVELOPER::spelled(const Shade &shade) -> String {
  const Float light = shade.lightness / ::WHOLE, at = shade.hue / ::SIXTH;
  const Float chroma =
    (1.0f - std::abs(::HALF * light - 1.0f)) * shade.saturation / ::WHOLE;
  return std::format(
    "#{:02x}{:02x}{:02x}{:02x}", ::channel(at, light, chroma),
    ::channel(at - 2.0f, light, chroma), ::channel(at + 2.0f, light, chroma),
    Whole(std::lround(shade.opacity / ::WHOLE * ::FULL)));
}
