// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "piano.internal.hpp"

namespace SOUND::VIEWS::ROLL {

struct Bench {
  Whole snap = 0, length = 0;
  Float loud = 0.0f;
  Flag free = false;
};
auto bench() -> Bench;

void dials();
void dials(SHELL::Session &session);

auto grained() -> Whole;

}  // namespace SOUND::VIEWS::ROLL

namespace SOUND::VIEWS::ROLL::RUNGS {

struct Rung {
  Whole pulses = 0;
  STRING::Hot name = "";
};

constexpr Whole CLIMBED = 16;

auto rung(Whole index) -> const Rung &;

auto climbed(const String &text, Float held) -> Float;

auto spanned(const String &text) -> Float;

auto lasting(Whole pulses) -> String;

auto counted(const String &text, Whole snap, Float held) -> Float;

}  // namespace SOUND::VIEWS::ROLL::RUNGS

namespace SOUND::VIEWS::ROLL::CELL {

void read(GUI::Handle page, STRING::Hot cell, const String &text);

auto typed(GUI::Handle page, STRING::Hot cell) -> Flag;

auto meant(GUI::Handle page, STRING::Hot cell) -> Float;

}  // namespace SOUND::VIEWS::ROLL::CELL

namespace SOUND::VIEWS::ROLL::KEPT {

constexpr STRING::Hot SNAP = "piano.bench.snap";
constexpr STRING::Hot LENGTH = "piano.bench.length";
constexpr STRING::Hot LOUD = "piano.bench.loud";

constexpr Float BEAT = 11.0f;
constexpr Float SHORTEST = 1.0f;
constexpr Float FORTE = 100.0f;

struct Values {
  Float snap = BEAT;
  Float length = SHORTEST;
  Float loud = FORTE;
};

auto values() -> const Values &;

void sync(GUI::Handle page);

void forget();

}  // namespace SOUND::VIEWS::ROLL::KEPT
