// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "master.internal.hpp"

namespace {
using namespace SOUND;
using MASTER::Digest;

constexpr Digest PRIME = 16777619u;

void digested(Digest &digest, Float held) {
  const Integer pulse = static_cast<Integer>(held * (SCALE - 1.0f));
  digest = (digest ^ Digest(pulse & 0xff)) * ::PRIME;
  digest = (digest ^ Digest((pulse >> 8) & 0xff)) * ::PRIME;
}

void stepped(MASTER::Folding &folding, MASTER::Tally &tally, Float held) {
  if (folding.begun)
    tally.step = std::max(tally.step, std::abs(held - folding.last));
  folding.last = held;
  folding.begun = true;
}

}  // namespace

void SOUND::MASTER::fold(
  Folding &folding, Tally &tally,
  const Vector<Vector<AUDIO::PLUGIN::Sample>> &lanes, Whole frames) {
  for (Whole frame = 0; frame < frames; ++frame)
    for (Whole lane = 0; lane < lanes.size(); ++lane) {
      const Float held = softened(lanes[lane][frame]);
      ::digested(folding.digest, held);
      if (lane == 0) ::stepped(folding, tally, held);
    }
}
