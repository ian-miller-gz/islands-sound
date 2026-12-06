// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "master.hpp"

auto SOUND::MASTER::softened(Float sample) -> Float {
  if (!(sample == sample)) return 0.0f;
  const Float size = std::fabs(sample);
  if (size <= KNEE) return sample;
  const Float room = 1.0f - KNEE;
  return std::copysign(KNEE + room * std::tanh((size - KNEE) / room), sample);
}

auto SOUND::MASTER::soften(Vector<Vector<Float>> &lanes) -> Whole {
  Whole over = 0;
  for (Vector<Float> &lane : lanes)
    for (Float &sample : lane) {
      over += std::fabs(sample) > KNEE || sample != sample ? 1 : 0;
      sample = softened(sample);
    }
  return over;
}
