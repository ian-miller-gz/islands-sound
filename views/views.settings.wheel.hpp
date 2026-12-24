// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.settings.colours.hpp"

namespace SOUND::VIEWS::COLOURS::PICKERS {

class Table {
 public:
  Table(GUI::Theme shade, DRESS::Main which, Float light);
  auto read(const DRESS::Pick &pick) const -> GFX::Color;

 private:
  static constexpr Whole HUES = 72, RINGS = 8;
  static constexpr Float TURN = 360.0f;
  auto at(Whole hue, Whole ring) const -> const GFX::Color &;
  Vector<GFX::Color> colors;
};

}  // namespace SOUND::VIEWS::COLOURS::PICKERS
