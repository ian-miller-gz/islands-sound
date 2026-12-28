// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/ladder.hpp>

#include "../views.changes.hpp"
#include "piano.internal.hpp"

namespace SOUND::VIEWS::ROLL::RULER {

constexpr Float CROWD = 44.0f;
constexpr STRING::Hot MARKED = "mark", LABELED = "label";

struct Band {
  String id;
  Whole system = 0;
  Float from = 0.0f, seen = 0.0f, top = 0.0f;
};

struct Seat {
  String id;
  VIEWS::Pool ticks;
  Whole cells = 0, born = 0;
  Flag capped = false;
};

auto seat(const String &band) -> Seat &;

auto seats() -> Vector<Seat> &;

auto overlay() -> String;

auto bands() -> Vector<Band>;

void lay(const Vector<Band> &bands);

void cycle(const Vector<Band> &bands, const GUI::SAC::LADDER::Rung &step);

void bared(const Vector<Band> &bands);

auto answers() -> Flag;

void lit(const Vector<Band> &bands, Flag editing);

void asked(const Band &band, const GUI::SAC::LADDER::Rung &step);

void shown(Flag wrapped);

auto top(Whole system) -> Float;

auto at(const Band &band, Integer pulses) -> Float;

auto banded(Float frames, Float west, Float scale) -> GUI::Position;

auto shut(Float frames, Float west, Float scale) -> GUI::Position;

auto unbanded(GUI::Position point, Float west, Float scale) -> Whole;

void washed(const Band &front);

auto rung() -> GUI::SAC::LADDER::Rung;

auto paced(const Band &band) -> Vector<GUI::SAC::LADDER::Mark>;

auto marks(const Band &band) -> Vector<GUI::SAC::LADDER::Mark>;

auto tick(const String &band, Whole at) -> String;

auto cell(const String &id, STRING::Hot part) -> String;

void place(
  GUI::Handle page, const String &parent, STRING::Hot kind, const String &id,
  GUI::Position at, GUI::Extent size);

void dress(
  const Band &band, const GUI::SAC::LADDER::Rung &step,
  const Vector<GUI::SAC::LADDER::Mark> &dressed);

void located(const Band &band, const Vector<GUI::SAC::LADDER::Mark> &dressed);

void capped(const Band &band);

void cells(
  const Band &band, const GUI::SAC::LADDER::Rung &step,
  const Vector<GUI::SAC::LADDER::Mark> &dressed);

auto wide(Integer at, Whole span) -> Float;

auto placed(Float pulses, Float west, Float scale) -> Float;

auto folded(Float frames, Float west, Float scale) -> GUI::Position;

auto unfolded(GUI::Position place, Float west, Float scale) -> Whole;

auto tape(const Band &band) -> VIEWS::CHANGES::Tape;

}  // namespace SOUND::VIEWS::ROLL::RULER
