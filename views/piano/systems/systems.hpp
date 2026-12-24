// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../../score.hpp"
#include "../../views.hpp"

namespace SOUND::VIEWS::ROLL::SYSTEMS {

struct System {
  Whole first = 0, last = NONE;
  Float top = 0.0f, deep = 0.0f, wide = 0.0f, north = 0.0f;
  Float size = 1.0f;
};

struct Place {
  Whole system = 0;
  Float x = 0.0f, y = 0.0f, size = 1.0f;
};

struct Piece {
  Whole system = 0;
  Float from = 0.0f, to = 0.0f, top = 0.0f, deep = 0.0f;
};

struct Seen {
  Whole from = 0, to = 0;
};

struct Run {
  STRING::Hot style = "";
  Float depth = 0.0f;
};

struct Travel {
  Integer pulses = 0, rows = 0;
};

void hung(
  GUI::Handle page, const String &id, const Vector<Piece> &pieces,
  const Run &run);

auto placed(Whole pulses) -> Place;

auto timed(GUI::Position point) -> Whole;

auto cut(Whole from, Whole to) -> Vector<Piece>;

auto pitched(GUI::Position point) -> Whole;

auto travelled(GUI::Position from, GUI::Position to) -> Travel;

auto edged(Whole system, Whole pulses) -> Float;
auto bounded(GUI::Position point) -> Whole;

void laid();

struct Rest {
  Whole at = 0;
  Float share = 0.0f;
};
auto rested(const Vector<System> &table, Flag papered) -> Rest;

void rested(const Vector<System> &table, const Rest &rest);

void aimed(const GUI::NGA::Wheel &turn);

auto regained() -> Flag;

void systems(SHELL::Session &session);

}  // namespace SOUND::VIEWS::ROLL::SYSTEMS

namespace SOUND::VIEWS::ROLL::SYSTEMS::GET {

auto systems() -> const Vector<System> &;

auto held(Float y) -> Whole;

auto deep() -> Float;

auto wrapped() -> Flag;

auto seen() -> Seen;

}  // namespace SOUND::VIEWS::ROLL::SYSTEMS::GET
