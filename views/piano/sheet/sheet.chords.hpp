// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "sheet.types.hpp"

namespace SOUND::VIEWS::ROLL::SHEET {

struct Piece {
  Whole at = 0, run = 0, base = PULSES, dots = 0;
  Flag three = false;
  Whole cell = 0;
};

struct Head {
  Whole row = NONE, pitch = 0, loud = 0, sign = NONE;
  Integer seat = 0;
  Float bend = 0.0f;
  Flag flipped = false, held = false, tied = false, echo = false;
};

struct Chord {
  Piece piece;
  Whole staff = 0, voice = 0, column = 0, group = NONE, flags = 0;
  Flag rest = false, full = false, down = false, paired = false;
  Flag hushed = false;
  Integer seat = 0;
  Whole raw = NONE;
  Float aside = 0.0f, tip = 0.0f;
  Vector<Head> heads;
};

struct Column {
  Whole at = 0, raw = 0;
  Float left = 0.0f, right = 0.0f, x = 0.0f;
  Flag turned = false;
  Float west = 0.0f, east = 0.0f;
};

struct Measure {
  Vector<Chord> chords;
  Vector<Column> columns;
  Float lead = 0.0f, x = 0.0f, wide = 0.0f;
  Integer high = 0, low = 0;
  Flag narrow = false;
};

struct Stave {
  Integer top = 0;
  Whole clef = 0;
};

struct Row {
  Whole first = 0, last = 0;
  Float head = 0.0f, north = 0.0f, deep = 0.0f, top = 0.0f, size = 1.0f;
};

struct Seat {
  Float x = 0.0f, y = 0.0f;
  Flag stands = false;
};

struct Sheet {
  Source source;
  Vector<Stave> staves;
  Vector<Bar> bars;
  Vector<Measure> measures;
  Vector<Row> rows;
  Vector<Seat> seats;
  Whole made = 0;
  Flag stale = false;
};

}  // namespace SOUND::VIEWS::ROLL::SHEET
