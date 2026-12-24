// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/gui/gui.hpp>
#include <span>

namespace SOUND::DRESS {

struct Choice {
  GFX::Color ground, accent, highlight;
  Flag paired = false;
  auto operator==(const Choice &) const -> Flag = default;
};

struct Range {
  Float least = 0.0f, most = 1.0f, tint = 0.0f;
  Float faint = 0.0f, full = 0.0f;
};

enum class Main { GROUND, ACCENT, HIGHLIGHT };

struct Pick {
  Float hue = 0.0f, full = 0.0f, light = 0.0f;
};

struct Ready {
  STRING::Hot name = "";
  Choice choice;
};

auto open(STRING::Hot assets) -> Status;

auto range(GUI::Theme shade) -> const Range &;

auto resting(GUI::Theme shade) -> const Choice &;

auto ready(GUI::Theme shade) -> std::span<const Ready>;

auto settled(GUI::Theme shade, const Choice &choice) -> Choice;

auto main(Choice &choice, Main which) -> GFX::Color &;

auto mixed(GUI::Theme shade, Main which, const Pick &pick) -> GFX::Color;

auto picked(GUI::Theme shade, Main which, const GFX::Color &color) -> Pick;

auto derived(GUI::Theme shade, const Choice &choice) -> Vector<GUI::Dye>;

auto spelled(const GFX::Color &color) -> String;

auto read(const String &text, GFX::Color &color) -> Flag;

}  // namespace SOUND::DRESS
