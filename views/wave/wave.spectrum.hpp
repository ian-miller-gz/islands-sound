// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../spectrum.hpp"
#include "wave.internal.hpp"

namespace SOUND::VIEWS::WAVE {

constexpr STRING::Hot BOTH = "waveboth";
constexpr Float CELL = 4.0f;
constexpr Whole MOST = 2048;
constexpr Float BAND = 4.0f;
constexpr Whole FEWEST = 16;
constexpr Float MARGIN = 0.5f;
constexpr Float BASE = 2.0f;
constexpr STRING::Hot PREFIXES[] = {"spectrum", "spectrumgrey"};

struct Show {
  STRING::Hot name = "";
  Flag peaks = true, rms = true, cells = false;
  STRING::Hot ink = PEAK;
};

auto show() -> const Show &;

auto settings() -> SPECTRUM::Settings;

auto map() -> Whole;

auto same(const Clip &one, const Clip &other) -> Flag;
auto same(const SPECTRUM::Settings &one, const SPECTRUM::Settings &other)
  -> Flag;

auto bands() -> Whole;

auto offset(const Clip &clip) -> Whole;

struct Cell {
  Float at = 0.0f, run = 0.0f, top = 0.0f, tall = 0.0f;
  Whole step = 0;
};

struct Span {
  Float west = 0.0f, east = 0.0f, step = 0.0f;
};

struct Tick {
  String said;
  Float top = 0.0f;
};

struct Laid {
  Vector<Cell> cells;
  Vector<Whole> counts;
  Vector<Flag> ready;
};

auto laid(const Vector<Clip> &seated, const Span &span, Float deep) -> Laid;

auto ready(const Clip &clip) -> Flag;

auto levels(const Clip &clip, Whole opens) -> Vector<Float>;

void cells(const Laid &laid);

void spectrum();
void spectrum(SHELL::Session &session);

void ticks();

void legend();

namespace LEGEND {

void build(GUI::Handle page);
void lay(GUI::Handle page, const GUI::Extent &box, Float top, Float floor);
void show(GUI::Handle page, Flag shown);
void drop(GUI::Handle page);

}  // namespace LEGEND

namespace GET {

auto style(Whole step) -> const String &;

auto laid() -> const Laid &;

auto ticks() -> const Vector<Tick> &;

}  // namespace GET

namespace SHED {

void cells();
void spectrum();
void ticks();
void legend();

}  // namespace SHED

}  // namespace SOUND::VIEWS::WAVE
