// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../score.hpp"

namespace SOUND::MELODY {

constexpr Whole HOP = 512;

struct Sung {
  Whole at = 0, frames = 0;
  Float pitch = 0.0f;
  Float level = 0.0f;
};

struct Line {
  Vector<Sung> notes;
  Vector<Float> trace;
  Float tuning = 0.0f;
};

using Watch = Flag (*)(Whole done);

auto read(const Vector<Vector<Float>> &lanes, Watch watch = nullptr) -> Line;

struct Fit {
  Whole grid = 0;
  Flag keyed = false;
};

struct Place {
  Whole at = 0, frames = 0;
  Vector<Tempo> tempos;
  Vector<Key> keys;
};

auto written(const Line &line, const Place &place, const Fit &fit) -> Score;

namespace DESK {

auto idle() -> Flag;

auto begin(Vector<Vector<Float>> &&lanes) -> Flag;

auto ended(Line &line) -> Flag;

auto done() -> Whole;

void cancel();

void close();

}  // namespace DESK

}  // namespace SOUND::MELODY
