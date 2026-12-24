// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cmath>
#include <island/gui/gui.hpp>

#include "sheet.hpp"

namespace SOUND::VIEWS::ROLL::SHEET::INK {

constexpr Whole NOTE = 0, ECHO = 1, LINE = 2, QUIET = 3, SPARE = 4, CHOSEN = 5,
                FLOATING = 6, LIFTED = 7;

struct Owner {
  Whole first = NONE, last = NONE;
  auto operator==(const Owner &) const -> Bool = default;
};

struct Glyph {
  String text;
  Float x = 0.0f, y = 0.0f, size = 0.0f;
  Whole ink = NOTE, row = NONE;
  Owner owner = {};
  auto operator==(const Glyph &) const -> Bool = default;
};

struct Block {
  Float x = 0.0f, y = 0.0f, wide = 0.0f, deep = 0.0f;
  Whole ink = NOTE;
  Owner owner = {};
  auto operator==(const Block &) const -> Bool = default;
};

struct Line {
  Float x = 0.0f, y = 0.0f, across = 0.0f, down = 0.0f, weight = 0.0f;
  Whole ink = NOTE;
  GUI::Shape::Run run = GUI::Shape::LINE;
  Owner owner = {};
  auto operator==(const Line &) const -> Bool = default;
};

struct Cut {
  Float across = 0.0f, over = 0.0f, size = 1.0f;
};

struct Page {
  Vector<Glyph> glyphs;
  Vector<Block> blocks;
  Vector<Line> lines;
};

}  // namespace SOUND::VIEWS::ROLL::SHEET::INK
