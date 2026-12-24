// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "master.hpp"

namespace SOUND::MASTER {

constexpr Digest SEED = 2166136261u;

struct Folding {
  Digest digest = SEED;
  Float last = 0.0f;
  Flag begun = false;
};

void fold(
  Folding &folding, Tally &tally,
  const Vector<Vector<AUDIO::PLUGIN::Sample>> &lanes, Whole frames);

void gathered(
  Vector<Vector<Float>> &lanes, const Vector<Source> &sources, Whole made,
  Whole span);

void readied(Whole from);

}  // namespace SOUND::MASTER
