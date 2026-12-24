// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "dress.scale.hpp"

namespace {
using namespace SOUND::DRESS;
using COLOUR::Polar;

constexpr STRING::Hot TRACKED[] = {"trace", "stripe"};
constexpr STRING::Hot PLATED[] = {"plate", "head", "wash", "idle"};
constexpr STRING::Hot SUNK[] = {"open"};
constexpr char TOP = '0';
constexpr Float DIM = 0.5f, SHADED = 0.975f, LIFTED = 1.008f;
constexpr Float PLATE = 0.70f, INK = 0.55f, HAIR = 0.0015f;

auto least(const Scale &scale, const Row &row) -> Float {
  if (!scale.day || row.role != Role::FIXED) return 0.0f;
  if (row.polar.light >= ::PLATE && stemmed(row.style, ::PLATED))
    return ::PLATE + ::HAIR;
  if (row.polar.light < ::INK || stemmed(row.style, ::SUNK)) return 0.0f;
  return ::INK + ::HAIR;
}

auto ramped(const Scale &scale, const Sheet &sheet, const Row &row)
  -> GFX::Color {
  const String lead = row.style.substr(0, row.style.size() - 1) + ::TOP;
  const Row &top = sheet.rows[seated(sheet.rows, lead, FILL)];
  const GFX::Color moved =
    COLOUR::toned(tone(scale, top), top.polar.chroma, top.polar.hue);
  Polar polar = row.polar;
  polar.light += COLOUR::polar(moved).light - top.polar.light;
  return COLOUR::color(polar);
}

}  // namespace

auto SOUND::DRESS::inked(const Scale &scale, const Sheet &sheet, const Row &row)
  -> GFX::Color {
  const GFX::Color solid = {row.color.r, row.color.g, row.color.b, 1.0f};
  if (solid == GFX::COLORS::WHITE || solid == GFX::COLORS::BLACK) return solid;
  if (stemmed(row.style, ::TRACKED) && row.style != ::TRACKED[0])
    return ::ramped(scale, sheet, row);
  Polar polar = hued(scale, row);
  Float luminance = tone(scale, row);
  if (row.role == Role::HIGHLIGHT && row.color.a == 1.0f)
    luminance *= row.polar.light < ::DIM ? ::SHADED : ::LIFTED;
  const GFX::Color color =
    COLOUR::toned(std::min(1.0f, luminance), polar.chroma, polar.hue);
  polar.light = ::least(scale, row);
  if (COLOUR::polar(color).light >= polar.light) return color;
  return COLOUR::color(polar);
}
