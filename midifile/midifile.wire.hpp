// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../score.hpp"

namespace SOUND::MIDIFILE {

enum Status : Whole {
  OFF = 0x80,
  ON = 0x90,
  TOUCH = 0xA0,
  CONTROL = 0xB0,
  PROGRAM = 0xC0,
  PRESSURE = 0xD0,
  BEND = 0xE0,
  SYSTEM = 0xF0,
  ESCAPE = 0xF7,
  META = 0xFF
};

enum Meta : Whole {
  NAME = 0x03,
  INSTRUMENT = 0x04,
  LYRIC = 0x05,
  MARKER = 0x06,
  CUE = 0x07,
  PORT = 0x21,
  END = 0x2F,
  PACE = 0x51,
  SIGNATURE = 0x58,
  KEYED = 0x59
};

enum Controller : Whole {
  DATA = 6,
  FINE = 38,
  STEPPED = 96,
  UNLISTED = 98,
  LISTED = 100,
  LISTING = 101,
  SILENCE = 120,
  RELEASE = 123
};

constexpr Whole SEVEN = 7, LOW = 0x7F, HIGH = 0x80;
constexpr Whole BYTE = 0xFF, WIDTH = 8;
constexpr Whole TAG = 4, LONG = 4, SHORT = 2;
constexpr STRING::Hot HEADER = "MThd", TRACK = "MTrk";
constexpr Whole PORTED = 16;
constexpr Float FULL = 127.0f;
constexpr Exact MINUTE = 60000000.0;

constexpr Whole HEAVIEST = 16777216;
constexpr Whole LONGEST = PULSES * 172800;
constexpr Whole WIDEST = 256;
constexpr Whole DENSEST = 524288;
constexpr Whole FULLEST = 1048576;
constexpr Whole MARKED = 16384;

constexpr Whole CENTRE = 8192;
constexpr Float RANGE = 2.0f;

}  // namespace SOUND::MIDIFILE
