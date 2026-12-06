// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <utility>

#include "spectrum.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::SPECTRUM;

void reorder(Wave &wave) {
  const Whole size = wave.real.size();
  for (Whole at = 1, swapped = 0; at < size; ++at) {
    Whole bit = size / RADIX;
    for (; swapped & bit; bit /= RADIX) swapped ^= bit;
    swapped ^= bit;
    if (at >= swapped) continue;
    std::swap(wave.real[at], wave.real[swapped]);
    std::swap(wave.imag[at], wave.imag[swapped]);
  }
}

}  // namespace

auto SOUND::SPECTRUM::turns(Whole size) -> Wave {
  Wave wave{Vector<Float>(size / RADIX), Vector<Float>(size / RADIX)};
  for (Whole at = 0; at < size / RADIX; ++at) {
    wave.real[at] = std::cos(TAU * Float(at) / Float(size));
    wave.imag[at] = -std::sin(TAU * Float(at) / Float(size));
  }
  return wave;
}

void SOUND::SPECTRUM::transform(Wave &wave, const Wave &turned) {
  ::reorder(wave);
  const Whole size = wave.real.size();
  for (Whole span = RADIX; span <= size; span *= RADIX)
    for (Whole start = 0; start < size; start += span)
      for (Whole at = 0; at < span / RADIX; ++at) {
        const Whole near = start + at, far = near + span / RADIX;
        const Float real = turned.real[at * (size / span)];
        const Float imag = turned.imag[at * (size / span)];
        const Float re = wave.real[far] * real - wave.imag[far] * imag;
        const Float im = wave.real[far] * imag + wave.imag[far] * real;
        wave.real[far] = wave.real[near] - re;
        wave.imag[far] = wave.imag[near] - im;
        wave.real[near] += re;
        wave.imag[near] += im;
      }
}
