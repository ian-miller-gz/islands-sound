// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>

#include "../lane/lane.face.hpp"
#include "wave.spectrum.hpp"

namespace {
using namespace SOUND;

auto held(Float value, Float resting) -> Float {
  return value < VIEWS::WAVE::ORIGIN ? resting : value;
}

}  // namespace

auto SOUND::VIEWS::WAVE::settings() -> SPECTRUM::Settings {
  const LANE::Face &face = LANE::seen(laned());
  const Flag sized = face.size < std::size(SPECTRUM::SIZES),
             scaled = face.scale < std::size(SPECTRUM::SCALES);
  return {
    .size = sized ? SPECTRUM::SIZES[face.size] : SPECTRUM::SIZE,
    .scale = scaled ? face.scale : SPECTRUM::SCALE,
    .gain = ::held(face.gain, SPECTRUM::GAIN),
    .range = ::held(face.range, SPECTRUM::RANGE)};
}

auto SOUND::VIEWS::WAVE::bands() -> Whole {
  return std::max(FEWEST, Whole(deep() / BAND));
}
