// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "dress.sheet.hpp"

namespace SOUND::DRESS {

struct Turn {
  Float hue = 0.0f, chroma = 1.0f;
};

struct Scale {
  Flag day = true;
  Flag toward = false;
  GFX::Color was, now;
  COLOUR::Polar from, to;
  Float start = 0.0f, shift = 0.0f, end = 0.0f;
  Turn ground, accent, highlight;
};

auto scaled(GUI::Theme shade, const Choice &choice) -> Scale;

auto tone(const Scale &scale, const Row &row) -> Float;

auto hued(const Scale &scale, const Row &row) -> COLOUR::Polar;

auto inked(const Scale &scale, const Sheet &sheet, const Row &row)
  -> GFX::Color;

auto veiled(
  const Scale &scale, const Sheet &sheet, const Row &row, const GFX::Color &ink,
  const Vector<GFX::Color> &worn) -> Float;

}  // namespace SOUND::DRESS
