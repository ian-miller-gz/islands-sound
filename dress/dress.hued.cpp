// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <numbers>

#include "dress.scale.hpp"

namespace {
using namespace SOUND::DRESS;
using COLOUR::Polar;

constexpr Float RADIAN = std::numbers::pi_v<Float> / 180.0f;
constexpr Float REACH = 2.2f, CALM = 0.75f, GREY = 0.004f;

auto neutral(const Scale &scale, const Row &row) -> Polar {
  const GFX::Color pole = scale.day ? GFX::COLORS::BLACK : GFX::COLORS::WHITE;
  const auto apart = [&](const GFX::Color &color) {
    return std::log(
      COLOUR::ratio({color.r, color.g, color.b, 1.0f}, scale.was));
  };
  const Float far = std::min(1.0f, ::REACH * apart(row.color) / apart(pole));
  const Float full = scale.ground.chroma;
  const Float held =
    full <= 1.0f ? full : 1.0f + (full - 1.0f) * (1.0f - far * ::CALM);
  if (row.polar.chroma <= ::GREY) return {0.0f, 0.0f, 0.0f};
  const Float spread = std::max(0.0f, std::cos(scale.ground.hue * ::RADIAN));
  const Float off = COLOUR::turned(row.polar.hue - scale.from.hue) * spread;
  const Float hue = scale.from.hue + scale.ground.hue + off;
  return {0.0f, row.polar.chroma * held, hue};
}

auto tinted(const Scale &scale, const Row &row) -> Polar {
  const auto across = [](const Polar &one) {
    return one.chroma * std::cos(one.hue * ::RADIAN);
  };
  const auto down = [](const Polar &one) {
    return one.chroma * std::sin(one.hue * ::RADIAN);
  };
  const Float a = across(row.polar) - across(scale.from) + across(scale.to);
  const Float b = down(row.polar) - down(scale.from) + down(scale.to);
  return {0.0f, std::hypot(a, b), std::atan2(b, a) / ::RADIAN};
}

auto turned(const Turn &turn, const Row &row) -> Polar {
  return {0.0f, row.polar.chroma * turn.chroma, row.polar.hue + turn.hue};
}

}  // namespace

auto SOUND::DRESS::hued(const Scale &scale, const Row &row) -> Polar {
  switch (row.role) {
    case Role::NEUTRAL:
      return ::neutral(scale, row);
    case Role::TINT:
      return ::tinted(scale, row);
    case Role::ACCENT:
      return ::turned(scale.accent, row);
    case Role::HIGHLIGHT:
      return ::turned(scale.highlight, row);
    case Role::FIXED:
      return row.polar;
  }
  return row.polar;
}
