// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "spectrum.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::SPECTRUM;

auto shared(Float from, Float to, Float width, Whole last) -> SPECTRUM::Band {
  SPECTRUM::Band band;
  const Whole first = std::min(last, Whole(from / width + HALF));
  const Whole end = std::min(last, Whole(to / width + HALF));
  for (Whole bin = first; bin <= end; ++bin) {
    const Float low = (Float(bin) - HALF) * width, high = low + width;
    const Float covered = std::min(to, high) - std::max(from, low);
    if (covered <= 0.0f) continue;
    band.shares.push_back({.bin = bin, .width = covered});
    band.width += covered;
  }
  return band;
}

}  // namespace

auto SOUND::SPECTRUM::table(const Settings &settings, Whole bands, Whole size)
  -> Vector<Band> {
  const Float width = Float(RATE) / Float(size);
  Vector<Band> rows;
  rows.reserve(bands);
  for (Whole row = 0; row < bands; ++row)
    rows.push_back(::shared(
      reach(settings, Float(row) / Float(bands)),
      reach(settings, Float(row + 1) / Float(bands)), width, size / RADIX));
  return rows;
}

auto SOUND::SPECTRUM::power(const Band &band, const Vector<Float> &powers)
  -> Float {
  if (band.width <= 0.0f) return 0.0f;
  Float sum = 0.0f;
  for (const Share &share : band.shares) sum += share.width * powers[share.bin];
  return sum / band.width;
}

auto SOUND::SPECTRUM::folded(const Take &take) -> Vector<Float> {
  if (take.lanes.empty()) return {};
  Vector<Float> mono(take.lanes.front().size(), 0.0f);
  for (const Vector<Float> &lane : take.lanes)
    for (Whole at = 0; at < std::min(mono.size(), lane.size()); ++at)
      mono[at] += lane[at] / Float(take.lanes.size());
  return mono;
}
