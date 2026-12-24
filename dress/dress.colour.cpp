// SPDX-License-Identifier: AGPL-3.0-or-later
#include "dress.colour.hpp"

#include <algorithm>
#include <cmath>
#include <numbers>

#include "dress.matrix.hpp"

namespace {
using namespace SOUND::DRESS::COLOUR;

constexpr Float KNEE = 0.04045f, BEND = 0.0031308f, SLOPE = 12.92f;
constexpr Float OFFSET = 0.055f, SCALE = 1.055f, GAMMA = 2.4f;
constexpr Float SPILL = 1e-4f;
constexpr Float RADIAN = std::numbers::pi_v<Float> / 180.0f;
constexpr Float WHOLE_TURN = 360.0f, HALF_TURN = 180.0f;
constexpr Whole HALVINGS = 14;

auto cube(Float value) -> Float { return value * value * value; }

auto linear(Float channel) -> Float {
  if (channel <= KNEE) return channel / SLOPE;
  return std::pow((channel + OFFSET) / SCALE, GAMMA);
}

auto linear(const GFX::Color &color) -> Triple {
  return {::linear(color.r), ::linear(color.g), ::linear(color.b)};
}

auto curved(Float channel) -> Float {
  const Float held = std::clamp(channel, 0.0f, 1.0f);
  if (held <= BEND) return held * SLOPE;
  return SCALE * std::pow(held, 1.0f / GAMMA) - OFFSET;
}

auto linear(const Polar &polar) -> Triple {
  const Float turn = polar.hue * RADIAN;
  const Triple cones = cross(
    UNLAB, {polar.light, polar.chroma * std::cos(turn),
            polar.chroma * std::sin(turn)});
  return cross(UNCONES, {::cube(cones.a), ::cube(cones.b), ::cube(cones.c)});
}

auto shown(const Triple &one) -> Flag {
  const auto [least, most] = std::minmax({one.a, one.b, one.c});
  return least >= -SPILL && most <= 1.0f + SPILL;
}

auto reached(Polar polar) -> Triple {
  const Triple whole = ::linear(polar);
  if (::shown(whole)) return whole;
  Float low = 0.0f, high = polar.chroma;
  for (Whole step = 0; step < HALVINGS; ++step) {
    polar.chroma = (low + high) / 2.0f;
    (::shown(::linear(polar)) ? low : high) = polar.chroma;
  }
  polar.chroma = low;
  return ::linear(polar);
}

}  // namespace

auto SOUND::DRESS::COLOUR::turned(Float degrees) -> Float {
  return degrees - WHOLE_TURN * std::floor((degrees + HALF_TURN) / WHOLE_TURN);
}

auto SOUND::DRESS::COLOUR::polar(const GFX::Color &color) -> Polar {
  const Triple cones = cross(CONES, ::linear(color));
  const Triple lab =
    cross(LAB, {std::cbrt(cones.a), std::cbrt(cones.b), std::cbrt(cones.c)});
  return {lab.a, std::hypot(lab.b, lab.c), std::atan2(lab.c, lab.b) / RADIAN};
}

auto SOUND::DRESS::COLOUR::color(const Polar &polar) -> GFX::Color {
  const Triple one = ::reached(polar);
  return stepped({::curved(one.a), ::curved(one.b), ::curved(one.c), 1.0f});
}

auto SOUND::DRESS::COLOUR::toned(Float luminance, Float chroma, Float hue)
  -> GFX::Color {
  Float low = 0.0f, high = 1.0f;
  for (Whole step = 0; step < HALVINGS; ++step) {
    const Float light = (low + high) / 2.0f;
    const Triple one = ::reached({light, chroma, hue});
    (dot(WEIGHTS, one) < luminance ? low : high) = light;
  }
  return color({(low + high) / 2.0f, chroma, hue});
}

auto SOUND::DRESS::COLOUR::luminance(const GFX::Color &color) -> Float {
  return dot(WEIGHTS, ::linear(color));
}
