// SPDX-License-Identifier: AGPL-3.0-or-later
#include "wave.spectrum.hpp"

auto SOUND::VIEWS::WAVE::same(const Clip &one, const Clip &other) -> Flag {
  return one.stock == other.stock && one.at == other.at &&
         one.from == other.from && one.frames == other.frames &&
         one.ratio == other.ratio && one.cents == other.cents &&
         one.tunes.size() == other.tunes.size();
}

auto SOUND::VIEWS::WAVE::same(
  const SPECTRUM::Settings &one, const SPECTRUM::Settings &other) -> Flag {
  return one.size == other.size && one.scale == other.scale &&
         one.gain == other.gain && one.range == other.range;
}
