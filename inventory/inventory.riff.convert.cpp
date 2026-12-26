// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../stretch.hpp"
#include "inventory.internal.hpp"
#include "inventory.riff.hpp"

auto SOUND::INVENTORY::RIFF::converted(
  const Vector<Float> &lane, Whole rate, Halt halt) -> Vector<Float> {
  return STRETCH::rated(lane, rate, RATE, halt);
}

void SOUND::INVENTORY::RIFF::rated(Vector<Vector<Float>> &lanes, Whole rate) {
  for (Vector<Float> &lane : lanes) lane = STRETCH::rated(lane, RATE, rate);
}
