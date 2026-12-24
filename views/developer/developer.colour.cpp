// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <format>

#include "../../text.hpp"
#include "developer.panel.hpp"
#include "developer.shade.hpp"

namespace {
using namespace SOUND;
namespace DEVELOPER = SOUND::VIEWS::DEVELOPER;
namespace PANEL = DEVELOPER::PANEL;
using DEVELOPER::Shade;

constexpr STRING::Hot CELL = "developer.{}", NAME = "developer.{}.name";

struct Slider {
  STRING::Hot name = "";
  Float Shade::*part = nullptr;
  Float most = 0.0f;
};

constexpr Slider SLIDERS[] = {
  {"hue", &Shade::hue, 360.0f},
  {"saturation", &Shade::saturation, 100.0f},
  {"lightness", &Shade::lightness, 100.0f},
  {"opacity", &Shade::opacity, 100.0f}};

Shade shade;
String made;

void taken(const String &value) {
  GFX::Color colour;
  if (value == ::made || !DEVELOPER::read(value, colour)) return;
  ::shade = DEVELOPER::shaded(colour);
  ::made = value;
}

auto slid(const Slider &slider) -> Flag {
  const GUI::Handle panel = DEVELOPER::panel();
  const String cell = std::format(::CELL, slider.name);
  const Flag moved = GUI::GET::dialled(panel, cell.c_str());
  Float &part = ::shade.*slider.part;
  if (moved) part = GUI::GET::value(panel, cell.c_str());
  GUI::set(
    panel, cell.c_str(),
    GUI::Dial{.most = slider.most, .graphic = GUI::Dial::BAR});
  GUI::set(panel, cell.c_str(), GUI::Value{part});
  PANEL::write(cell, DEVELOPER::number(std::round(part)));
  return moved;
}

}  // namespace

auto SOUND::VIEWS::DEVELOPER::PANEL::coloured(String &value) -> Flag {
  const GUI::Handle panel = DEVELOPER::panel();
  ::taken(value);
  Flag moved = false;
  for (const Slider &slider : ::SLIDERS) {
    const GUI::Visibility shown{!value.empty()};
    GUI::set(panel, std::format(::CELL, slider.name).c_str(), shown);
    GUI::set(panel, std::format(::NAME, slider.name).c_str(), shown);
    if (shown.visible) moved = ::slid(slider) || moved;
  }
  if (moved) value = ::made = spelled(::shade);
  return moved;
}
