// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../score.hpp"
#include "track/lane.hpp"

namespace SOUND::ARRANGEMENT {

namespace TRACK::COLOUR {

constexpr Whole HUES = 6;
constexpr Whole TONES = 4;
constexpr Whole COUNT = HUES * TONES;

}  // namespace TRACK::COLOUR

struct Track {
  String name;
  Vector<TRACK::Lane> lanes;
  String root;
  Flag bus = false;
  Whole colour = NONE;
  Flag muted = false, solo = false;
};

}  // namespace SOUND::ARRANGEMENT
