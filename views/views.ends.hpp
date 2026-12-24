// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/gui.hpp>

#include "../score.hpp"

namespace SOUND::VIEWS::ENDS {

constexpr Float HEADED = 8.0f, HELD = 16.0f;

constexpr Float UNSET = -1.0f;
constexpr Float UNWORN = -1.0f;

struct Line {
  Whole stock = NONE;
  Whole floor = 0, length = 0;
  Float west = 0.0f, room = 0.0f;
  Whole opens = 0;
  Float top = 0.0f;
  Float at = UNSET, deep = 0.0f;
  Whole most = 0;
};

struct Bed {
  String board;
  Float deep = 0.0f, scale = 1.0f;
  Float grain = 1.0f;
  Whole snap = 0;
  Float under = 0.0f;
  Float grip = HEADED, over = 0.0f;
  Flag still = false;
  Whole (*read)() = nullptr;
};

struct Pool {
  Whole stood = 0;
  Vector<Float> worn;
};

constexpr STRING::Hot BED = "end";
constexpr STRING::Hot GRIP = "grip";
constexpr STRING::Hot HEAD = "head";
constexpr STRING::Hot RUN = "run";
constexpr STRING::Hot LOOP = "bed";
constexpr STRING::Hot MUTED = "loopbed";
constexpr Float LAID = 0.5f;

auto bedded(const Bed &bed) -> String;

auto headed(const Bed &bed) -> Float;

void build(GUI::Handle page, const Bed &bed, Whole count, Pool &pool);

void lay(
  GUI::Handle page, const Bed &bed, const Vector<Line> &lines, Pool &pool);

void bare(GUI::Handle page, const Bed &bed, Pool &pool);

auto named(const Bed &bed, Whole row) -> String;

auto snapped(const Bed &bed, const Line &line, Whole length) -> Whole;
auto reached(
  GUI::Handle page, const Bed &bed, const Line &line, const String &grip)
  -> Whole;

auto pulled(
  GUI::Handle page, const Bed &bed, const Line &line, const String &grip,
  Float &worn) -> Flag;
void release(const String &grip);

auto followed(const Bed &bed, const Line &line) -> Line;

auto length(Whole stock) -> Whole;

auto placed(const Bed &bed, const Line &line) -> Float;

auto deepened(const Bed &bed, const Line &line) -> Float;

void spread(GUI::Handle page, const Bed &bed, Whole row);
void spread(GUI::Handle page, const Bed &bed, const Line &line, Whole row);

}  // namespace SOUND::VIEWS::ENDS
