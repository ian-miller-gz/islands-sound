// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <charconv>
#include <cmath>
#include <format>

#include "dress.hpp"

namespace {

constexpr Float STEPS = 255.0f;
constexpr Whole PAIR = 2, SHORT = 6, LONG = 8;
constexpr Whole BASE = 16;
constexpr char MARK = '#';
constexpr STRING::Hot SPELLED = "#{:02x}{:02x}{:02x}";

auto stepped(Float channel) -> Whole {
  return static_cast<Whole>(std::round(channel * ::STEPS));
}

}  // namespace

auto SOUND::DRESS::spelled(const GFX::Color &color) -> String {
  return std::format(
    ::SPELLED, ::stepped(color.r), ::stepped(color.g), ::stepped(color.b));
}

auto SOUND::DRESS::read(const String &text, GFX::Color &color) -> Flag {
  const Whole from = text.starts_with(::MARK) ? 1 : 0;
  const Whole size = text.size() - from;
  if (size != ::SHORT && size != ::LONG) return false;
  Float channels[] = {0.0f, 0.0f, 0.0f, 1.0f};
  for (Whole pair = 0; pair * ::PAIR < size; ++pair) {
    const char *at = text.data() + from + pair * ::PAIR;
    Whole value = 0;
    const auto done = std::from_chars(at, at + ::PAIR, value, ::BASE);
    if (done.ptr != at + ::PAIR || done.ec != std::errc()) return false;
    channels[pair] = static_cast<Float>(value) / ::STEPS;
  }
  color = {channels[0], channels[1], channels[2], channels[3]};
  return true;
}
