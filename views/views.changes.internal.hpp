// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.changes.hpp"
#include "views.cycle.hpp"
#include "views.ruler.hpp"

namespace SOUND::VIEWS::CHANGES {

constexpr Float NUMERALS = RULER::PAD + RULER::LETTER;
constexpr Float UPPER = NUMERALS;
constexpr Float LOWER = UPPER + BAND + INSET;

struct Cut {
  Float letter, deep, upper, lower, dialled, typed, keyed;
};

constexpr Cut RULED{11.0f, BAND + INSET, UPPER, LOWER, DIALLED, TYPED, KEYED};
constexpr Cut PAGED{14.0f, 16.0f, 15.0f, 15.0f, 52.0f, 48.0f, 116.0f};

constexpr auto cut(const Tape &tape) -> const Cut & {
  return tape.paged ? PAGED : RULED;
}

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
  Flag still = false;
};

auto seated(const Tape &tape) -> Laid &;

struct Beside {
  STRING::Hot stem = "";
  Whole at = 0;
  Float east = 0.0f;
};

auto abreast(const Tape &tape, const Laid &seats) -> Vector<Beside>;

auto beside(const Vector<Beside> &band, STRING::Hot stem, Whole at) -> Float;

auto mark(const String &strip, const Seats &seats, Whole at) -> String;

void build(GUI::Handle page, const Tape &tape, Seats &seats, Whole count);

constexpr Float RIDDEN = HANDLE + 1.0f;

void beside(
  GUI::Handle page, const String &grip, const String &mark, Flag carries);

void cleared(GUI::Handle page, const Tape &tape, Laid &seats);

}  // namespace SOUND::VIEWS::CHANGES
