// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>
#include <common/fields.hpp>
#include <island/gui/gui.hpp>
#include <island/gui/nga.hpp>

#include "../constants.hpp"

namespace SOUND::VIEWS {

namespace WHEEL {
inline const CONSTANTS::Constant STEP{
  "wheel.zoom", "Zoom per wheel notch", 1.1f, 1.01f, 1.5f};
}  // namespace WHEEL

struct Dash {
  Float at = 0.0f, run = 0.0f, deep = 0.0f;
  auto operator==(const Dash &) const -> Bool = default;
};

using Placed = Float (*)(Whole frames);

struct Overview {
  Vector<Dash> dashes;
  Whole reach = 0;
  Placed placed = nullptr;
  Float wide = 0.0f, from = 0.0f, to = 0.0f;
  void (*scrolled)(Float at) = nullptr;
};

struct View {
  STRING::Hot name = "";
  Whole place = 0;
  Flag panel = false;
  Flag opening = false;

  Flag flat = false;

  Flag (*split)() = nullptr;

  GUI::Extent (*least)() = nullptr;

  GUI::Extent (*most)() = nullptr;

  void (*bound)() = nullptr;

  Vector<STRING::Hot> controls;
  void (*seat)() = nullptr;
  void (*run)() = nullptr;

  void (*door)() = nullptr;

  void (*state)(SHELL::Session &) = nullptr;

  Vector<SHELL::Command> words;

  const View *(*faced)() = nullptr;

  Overview (*overview)() = nullptr;

  void (*keep)(FIELDS::Map &face) = nullptr;

  void (*restore)(const FIELDS::Map &face) = nullptr;

  void (*shed)() = nullptr;

  void (*carry)(Whole region, FIELDS::Map &facts) = nullptr;

  void (*carried)(Whole region, const FIELDS::Map &facts) = nullptr;

  Flag (*spread)(const GUI::NGA::Wheel &turn) = nullptr;
  void (*aimed)(const GUI::NGA::Wheel &turn) = nullptr;
};

}  // namespace SOUND::VIEWS
