// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/audio.hpp>

#include "../stock.hpp"

namespace SOUND::PACE {
struct Line;
}  // namespace SOUND::PACE

namespace SOUND::CONTROL {

auto intake() -> const PACE::Line &;

}  // namespace SOUND::CONTROL

namespace SOUND::CONTROL::PROBE {

void begin();
void end();

void taken(
  const AUDIO::Sample *from, Whole frames, Whole lanes, Whole at);

auto reaches(Whole count) -> Flag;

auto late(const Vector<Whole> &due) -> Vector<Integer>;

}  // namespace SOUND::CONTROL::PROBE
