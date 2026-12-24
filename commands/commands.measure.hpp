// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../score.hpp"

namespace SOUND::COMMANDS::MEASURE {

enum class End { NONE, HEARD, SILENT, UNEVEN, BUSY, MUTE };

struct Outcome {
  Whole runs = 0;
  End end = End::NONE;
  Integer frames = 0;

  Vector<Integer> delays;
};

void start();
void tend();

auto running() -> Flag;
auto outcome() -> const Outcome &;

}  // namespace SOUND::COMMANDS::MEASURE
