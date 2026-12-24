// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../levels/levels.hpp"
#include "../views.hpp"

namespace SOUND::VIEWS::MIXER {

constexpr STRING::Hot NAME = "mixer";

struct Send {
  String text;
  Whole track = NONE;
};

struct Strip {
  Whole track = NONE;
  String root, name;
  Whole colour = NONE;
  Vector<Send> sends;
};

struct Desk {
  Vector<Strip> strips;
  Flag mastered = false;
  Whole most = 0;
};

auto desk() -> const Desk &;

struct Seat {
  Float deep = 0.0f;
  Whole lines = 0;
  Float pan = 0.0f, doors = 0.0f, zone = 0.0f, run = 0.0f, typed = 0.0f;
};

auto seat(Float deep, Whole most) -> Seat;

constexpr Float WIDE = 92.0f;
constexpr Float STEP = 96.0f;
constexpr Float PAD = 6.0f;
constexpr Float DOOR = 22.0f;
constexpr Float LINE = 20.0f;
constexpr Float HEAD = 32.0f;
constexpr Float CAP = 14.0f;
constexpr Float LETTER = 13.0f;

auto board() -> String;
auto named(Whole at) -> String;

auto pinned() -> String;

void build(GUI::Handle page, const String &id);

void place(GUI::Handle page, const String &id, const Seat &seat);

void sends(
  GUI::Handle page, const String &id, const Strip &strip, const Seat &seat);

void run(
  GUI::Handle page, const String &id, const Strip &strip, const Seat &seat);

void frame(GUI::Handle page, const Desk &desk);

void wheel(GUI::Handle page, const Desk &desk);

void follow(GUI::Handle page, const Desk &desk);

auto west(GUI::Handle page) -> Float;
auto room(GUI::Handle page, const Desk &desk) -> Float;

auto rolled(const Desk &desk) -> Whole;

void scroll(GUI::Handle page, const Desk &desk, Float west);

}  // namespace SOUND::VIEWS::MIXER
