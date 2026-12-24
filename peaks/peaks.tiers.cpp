// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "peaks.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::PEAKS;

auto finest(const Take &take) -> Vector<Peak> {
  const Whole frames = PEAKS::length(take);
  Vector<Peak> buckets(PEAKS::shared(frames, GRAIN));
  for (Whole at = 0; at < buckets.size(); ++at)
    buckets[at] =
      PEAKS::scan(take, at * GRAIN, std::min((at + 1) * GRAIN, frames));
  return buckets;
}

auto coarser(const Tier &tier) -> Vector<Peak> {
  const Whole wide = tier.span * STEP;
  Vector<Peak> buckets;
  for (Whole at = 0; at * wide < tier.length; ++at)
    buckets.push_back(
      PEAKS::mean(
        tier.fold(
          OPEN, at * STEP, std::min((at + 1) * STEP, tier.buckets.size())),
        Float(std::min(wide, tier.length - at * wide))));
  return buckets;
}

}  // namespace

auto SOUND::PEAKS::scan(const Take &take, Whole from, Whole to) -> Peak {
  Peak peak = OPEN;
  for (const Vector<Float> &lane : take.lanes) {
    const Float *samples = lane.data();
    const Whole last = std::min(to, lane.size());
    for (Whole at = from; at < last; ++at) {
      peak.least = std::min(peak.least, samples[at]);
      peak.most = std::max(peak.most, samples[at]);
      peak.power += samples[at] * samples[at];
    }
  }
  return mean(peak, Float((to - from) * take.lanes.size()));
}

auto SOUND::PEAKS::length(const Take &take) -> Whole {
  return take.lanes.empty() ? 0 : take.lanes[0].size();
}

auto SOUND::PEAKS::shared(Whole count, Whole each) -> Whole {
  return (count + each - 1) / each;
}

auto SOUND::PEAKS::mean(Peak peak, Float count) -> Peak {
  peak.power = count > 0.0f ? peak.power / count : 0.0f;
  return peak;
}

auto SOUND::PEAKS::Tier::fold(Peak peak, Whole from, Whole to) const -> Peak {
  for (Whole at = from; at < to; ++at) {
    const Peak &one = buckets[at];
    const Float weight = Float(std::min(span, length - at * span));
    peak = {
      std::min(peak.least, one.least), std::max(peak.most, one.most),
      peak.power + one.power * weight};
  }
  return peak;
}

auto SOUND::PEAKS::level(const Take &take) -> Level {
  const Whole length = PEAKS::length(take);
  Level level = {{::finest(take)}};
  for (Whole span = GRAIN; level.tiers.back().size() > STEP; span *= STEP)
    level.tiers.push_back(::coarser({level.tiers.back(), span, length}));
  return level;
}
