// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>
#include <common/fields.hpp>
#include <island/gui/gui.hpp>
#include <island/gui/nga.hpp>

namespace SOUND::VIEWS {

namespace WHEEL {
constexpr Float STEP = 1.1f;
}  // namespace WHEEL

struct Dash {
  Float at = 0.0f, run = 0.0f, deep = 0.0f;
};

using Placed = Float (*)(Whole frames);

struct Overview {
  Vector<Dash> dashes;
  Whole reach = 0;
  Placed placed = nullptr;
};

struct View {
  STRING::Hot name = "";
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
};

}  // namespace SOUND::VIEWS
