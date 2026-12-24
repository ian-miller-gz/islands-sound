// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../control.hpp"
#include "../inventory.hpp"
#include "../timeline.hpp"

namespace SOUND::COMMANDS::RIDE {

struct Stroke {
  Whole from = 0, to = 0;
  Vector<Turn> points;
  Vector<Float> after;
};

struct Ridden {
  Address address;
  Whole track = NONE;
  String name;
  AUDIO::PLUGIN::Control control;
  Vector<Stroke> strokes;
};

auto strokes(const CONTROL::Take &take, const Ridden &ridden) -> Vector<Stroke>;

auto thinned(const Vector<Turn> &points, Flag stepped) -> Vector<Turn>;

auto overlaid(const Vector<Turn> &stood, Whole number, const Stroke &stroke)
  -> Vector<Turn>;

auto unrolled(const Stock &stock, const ARRANGEMENT::TRACK::LANE::Clip &clip)
  -> Vector<Turn>;

auto within(const Stroke &stroke, const ARRANGEMENT::TRACK::LANE::Clip &clip)
  -> Stroke;

auto lane(const Ridden &ridden) -> Whole;

void laid(const Ridden &ridden);

}  // namespace SOUND::COMMANDS::RIDE
