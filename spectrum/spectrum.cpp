// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <iterator>
#include <numeric>

#include "spectrum.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::SPECTRUM;

constexpr Float DECIBELS = 10.0f;
constexpr Float FLOOR = -240.0f;

struct Frame {
  Vector<Float> window;
  Float scale = 0.0f;
  Wave turned;
  Vector<Band> rows;
};

auto sized(const Settings &settings) -> Whole {
  return std::ranges::find(SIZES, settings.size) == std::end(SIZES)
           ? SIZE
           : settings.size;
}

auto framed(const Settings &settings, Whole bands) -> Frame {
  const Whole size = ::sized(settings);
  Frame frame{.window = Vector<Float>(size), .turned = turns(size)};
  for (Whole at = 0; at < size; ++at)
    frame.window[at] = HALF - HALF * std::cos(TAU * Float(at) / Float(size));
  const Float sum =
    std::accumulate(frame.window.begin(), frame.window.end(), 0.0f);
  frame.scale = Float(RADIX) / sum;
  frame.rows = table(settings, bands, size);
  return frame;
}

auto powers(const Vector<Float> &folded, const Frame &frame, Whole middle)
  -> Vector<Float> {
  const Whole size = frame.window.size();
  Wave wave{Vector<Float>(size, 0.0f), Vector<Float>(size, 0.0f)};
  for (Whole at = 0; at < size; ++at) {
    const Whole read = middle + at;
    if (read >= size / RADIX && read - size / RADIX < folded.size())
      wave.real[at] = folded[read - size / RADIX] * frame.window[at];
  }
  transform(wave, frame.turned);
  Vector<Float> bins(size / RADIX + 1);
  for (Whole bin = 0; bin < bins.size(); ++bin) {
    const Float re = wave.real[bin] * frame.scale;
    const Float im = wave.imag[bin] * frame.scale;
    bins[bin] = re * re + im * im;
  }
  return bins;
}

auto decibels(Float power) -> Float {
  return power > 0.0f ? std::max(FLOOR, DECIBELS * std::log10(power)) : FLOOR;
}

}  // namespace

auto SOUND::SPECTRUM::picture(
  const Vector<Float> &folded, const Settings &settings,
  Whole bands) -> Picture {
  const Frame frame = ::framed(settings, bands);
  const Whole hop = frame.window.size() / OVERLAP;
  Picture made{.hop = hop, .bands = bands, .ready = true};
  const Whole columns = bands == 0 ? 0 : (folded.size() + hop - 1) / hop;
  made.levels.reserve(columns * bands);
  for (Whole column = 0; column < columns; ++column) {
    const Vector<Float> bins =
      ::powers(folded, frame, column * hop + hop / RADIX);
    for (const Band &row : frame.rows)
      made.levels.push_back(::decibels(power(row, bins)));
  }
  return made;
}

auto SOUND::SPECTRUM::step(const Settings &settings, Float decibels) -> Whole {
  if (settings.range <= 0.0f) return NONE;
  const Float along =
    (decibels + settings.gain + settings.range) / settings.range;
  if (!(along >= 0.0f)) return NONE;
  return Whole(std::min(Float(STEPS - 1), along * Float(STEPS)));
}
