// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.changes.hpp"
#include "views.internal.hpp"

namespace SOUND::VIEWS::CHANGES {

constexpr Float NUMERALS = RULER::PAD + RULER::LETTER;
constexpr Float UPPER = NUMERALS;
constexpr Float LOWER = UPPER + BAND + INSET;

struct Seats {
  STRING::Hot stem, widget;
  Float wide, down, head;
  auto (*erase)(Whole at) -> Flag;
  auto (*move)(Whole from, Whole to) -> Flag;
  auto (*lifted)(Whole at, Whole frame) -> Whole = nullptr;
  Whole stood = 0;
};

struct Laid {
  String strip;
  Seats tempos, metres, keys;
  Whole born = 0;
};

auto seated(const String &strip) -> Laid &;

struct Beside {
  STRING::Hot stem = "";
  Whole at = 0;
  Float east = 0.0f;
};

auto abreast(const Tape &tape, const Laid &seats) -> Vector<Beside>;

auto beside(const Vector<Beside> &band, STRING::Hot stem, Whole at) -> Float;

auto mark(const String &strip, const Seats &seats, Whole at) -> String;

void build(GUI::Handle page, const String &strip, Seats &seats, Whole count);

}  // namespace SOUND::VIEWS::CHANGES
