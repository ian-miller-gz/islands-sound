// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "melody.hpp"

namespace SOUND::MELODY {

constexpr Whole DOWN = 2;
constexpr Whole STRIDE = HOP / DOWN;
constexpr Whole GRAINS = 4;
constexpr Whole GRAIN = STRIDE / GRAINS;
constexpr Float SAMPLED = Float(RATE) / DOWN;
constexpr Float HOPS = Float(RATE) / HOP;
constexpr Float HALF = 0.5f;

struct Dip {
  Float pitch = 0.0f, cost = 0.0f;
};

struct Levels {
  Vector<Float> full, upper;
};

struct Piece {
  Whole first = 0, last = 0;
  Float pitch = 0.0f;
  Flag struck = false;
};

auto sifted(const Vector<Vector<Float>> &lanes) -> Vector<Float>;

auto levels(const Vector<Float> &mono) -> Levels;

auto weighed(Vector<Dip> found) -> Vector<Dip>;

auto dips(const Vector<Float> &mono, Watch watch) -> Vector<Vector<Dip>>;

auto traced(const Vector<Vector<Dip>> &dips, const Levels &levels)
  -> Vector<Float>;

auto slopes(const Vector<Float> &trace) -> Vector<Float>;

auto tuned(const Vector<Float> &trace, const Vector<Float> &slopes) -> Float;

auto runs(const Vector<Float> &trace, const Levels &levels) -> Vector<Piece>;

auto stepped(
  const Piece &run, const Vector<Float> &trace, const Vector<Float> &slopes,
  Float tuning) -> Vector<Piece>;

void settled(
  Vector<Piece> &pieces, const Vector<Float> &trace,
  const Vector<Float> &slopes);

auto struck(const Piece &piece, const Levels &levels) -> Vector<Piece>;

auto held(
  const Piece &piece, const Vector<Float> &trace, const Vector<Float> &slopes)
  -> Float;

auto edged(const Piece &piece, const Levels &levels) -> Sung;

auto gridded(const Vector<Note> &notes, Whole opens, Whole grid)
  -> Vector<Note>;

}  // namespace SOUND::MELODY
