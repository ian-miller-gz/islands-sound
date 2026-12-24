// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../score.hpp"
#include "../stock.hpp"

namespace SOUND::MIDIFILE {

constexpr Whole DRUMS = 9;

struct Part {
  String name;
  Whole channel = 0;
  Vector<Note> notes;
  Vector<Turn> turns;
  Vector<Choice> choices;
  Vector<Turn> bends;
};

struct File {
  String name;
  Vector<Part> parts;
  Vector<Tempo> tempos;
  Vector<Metre> metres;
  Vector<Key> keys;
  Vector<Tag> tags;
  Whole length = 0;
  Flag timed = false;
  Whole touches = 0, lyrics = 0;
};

namespace REFUSAL {

constexpr STRING::Hot FOREIGN = "not MIDI";
constexpr STRING::Hot CUT = "file cut short";
constexpr STRING::Hot DAMAGED = "damaged event";
constexpr STRING::Hot CLOCKLESS = "no time division";
constexpr STRING::Hot SEPARATE = "format 2 patterns";
constexpr STRING::Hot UNKNOWN = "unknown format";
constexpr STRING::Hot LARGE = "file too large";
constexpr STRING::Hot LONG = "song too long";
constexpr STRING::Hot EMPTY = "no notes";

}  // namespace REFUSAL

auto read(const Vector<Byte> &bytes, File &file) -> STRING::Hot;

auto write(const File &file) -> Vector<Byte>;

}  // namespace SOUND::MIDIFILE
