// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "dress.colour.hpp"
#include "dress.hpp"

namespace SOUND::DRESS {

enum class Role { NEUTRAL, TINT, ACCENT, HIGHLIGHT, FIXED };

struct Row {
  String style, key;
  GFX::Color color;
  COLOUR::Polar polar;
  Role role = Role::NEUTRAL;
};

struct Sheet {
  Vector<Row> rows;
  Choice resting;
};

constexpr STRING::Hot FILL = "color", HOVER = "hover", PRESS = "press",
                      EDGE = "edge";

auto stemmed(const String &name, std::span<const STRING::Hot> stems) -> Flag;

auto role(const String &style, const String &key, const COLOUR::Polar &polar)
  -> Role;

auto sheet(GUI::Theme shade) -> const Sheet &;

auto seated(const Vector<Row> &rows, const String &style, STRING::Hot key)
  -> Whole;

}  // namespace SOUND::DRESS
