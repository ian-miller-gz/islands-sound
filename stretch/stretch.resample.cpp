// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <numbers>

#include "stretch.internal.hpp"

namespace {
using namespace SOUND;

constexpr Exact PI = std::numbers::pi_v<Exact>;
constexpr Exact UNIT = 1.0;
constexpr Exact HALF = 0.5;
constexpr Whole WATCH = 4096;

auto sampled(const Vector<Float> &lane, Exact place, Exact cutoff) -> Float {
  const Exact reach = STRETCH::CROSSINGS / cutoff;
  const auto low = static_cast<Integer>(std::ceil(place - reach));
  const auto high = static_cast<Integer>(std::floor(place + reach));
  Exact sum = 0.0, weight = 0.0;
  for (Integer at = std::max<Integer>(low, 0);
       at <= high && at < static_cast<Integer>(lane.size()); ++at) {
    const Exact gain = STRETCH::kernel(place - Exact(at), cutoff);
    sum += gain * Exact(lane[Whole(at)]);
    weight += gain;
  }
  return weight == 0.0 ? 0.0f : Float(sum / weight);
}

}  // namespace

auto SOUND::STRETCH::kernel(Exact apart, Exact cutoff) -> Exact {
  const Exact reach = CROSSINGS / cutoff;
  if (std::abs(apart) >= reach) return 0.0;
  const Exact turned = ::PI * apart * cutoff;
  const Exact sinc = turned == 0.0 ? ::UNIT : std::sin(turned) / turned;
  return cutoff * sinc * (::HALF + ::HALF * std::cos(::PI * apart / reach));
}

auto SOUND::STRETCH::resampled(
  const Vector<Float> &lane, Exact step, Whole frames, Halt halt)
  -> Vector<Float> {
  Vector<Float> made(frames, 0.0f);
  if (lane.empty() || step <= 0.0) return made;
  const Exact cutoff = std::min(::UNIT, ::UNIT / step);
  for (Whole at = 0; at < frames; ++at) {
    if (at % ::WATCH == 0 && halted(halt)) break;
    made[at] = ::sampled(lane, Exact(at) * step, cutoff);
  }
  return made;
}

auto SOUND::STRETCH::length(const Take &take) -> Whole {
  return take.lanes.empty() ? 0 : take.lanes[0].size();
}

auto SOUND::STRETCH::summed(const Take &take) -> Vector<Float> {
  Vector<Float> sum(length(take), 0.0f);
  for (const Vector<Float> &lane : take.lanes)
    for (Whole at = 0; at < std::min(sum.size(), lane.size()); ++at)
      sum[at] += lane[at];
  return sum;
}

auto SOUND::STRETCH::resampled(const Take &take, Whole frames, Halt halt)
  -> Take {
  Take made = {.path = take.path, .lanes = {}};
  for (const Vector<Float> &lane : take.lanes)
    made.lanes.push_back(
      lane.size() == frames
        ? lane
        : resampled(lane, Exact(lane.size()) / Exact(frames), frames, halt));
  return made;
}

auto SOUND::STRETCH::stretched(
  const Take &take, Float ratio, Integer cents, Halt halt) -> Take {
  if (ratio == SAME && cents == 0) return take;
  const Float shift = std::exp2(Float(cents) / OCTAVE);
  const Whole frames =
    Whole(std::lround(std::max(Float(length(take)) * ratio, 0.0f)));
  return resampled(scaled(take, ratio * shift, halt), frames, halt);
}
