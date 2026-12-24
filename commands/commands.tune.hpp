// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../contour.hpp"
#include "../timeline.hpp"

namespace SOUND::COMMANDS::TUNE {

auto tunes(const ARRANGEMENT::TRACK::LANE::Clip &plain, Float strength)
  -> Vector<ARRANGEMENT::TRACK::LANE::Tune>;

auto sourced(const ARRANGEMENT::TRACK::LANE::Clip &clip)
  -> CONTOUR::DESK::Source;

void ask(Whole track, Whole lane, Whole placement, Float strength);

auto asked(Whole track, Whole lane, Whole placement) -> Flag;

void cancel();

void tend();

}  // namespace SOUND::COMMANDS::TUNE
