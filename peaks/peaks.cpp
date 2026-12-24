// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "peaks.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::PEAKS;

auto climbed(const Level &level, Whole length, Whole from, Whole to) -> Peak {
  Peak peak = OPEN;
  Whole span = GRAIN;
  for (Whole at = 0; from < to; ++at, span *= STEP, from /= STEP, to /= STEP) {
    const Tier tier = {level.tiers[at], span, length};
    const Flag last = at + 1 == level.tiers.size();
    const Whole opens =
      last ? to : std::min(to, PEAKS::shared(from, STEP) * STEP);
    peak = tier.fold(peak, from, opens);
    if (opens == to) break;
    const Whole shuts = std::max(opens, to / STEP * STEP);
    peak = tier.fold(peak, shuts, to);
    from = opens;
    to = shuts;
  }
  return peak;
}

}  // namespace

auto SOUND::PEAKS::peak(
  const Take &take, const Level &level, Whole from, Whole frames) -> Peak {
  const Whole length = PEAKS::length(take);
  const Whole begin = std::min(from, length);
  const Whole end = begin + std::min(frames, length - begin);
  if (begin >= end) return {};
  if (end - begin <= GRAIN || level.tiers.empty())
    return PEAKS::scan(take, begin, end);
  const Whole low = begin / GRAIN, high = PEAKS::shared(end, GRAIN);
  return PEAKS::mean(
    ::climbed(level, length, low, high),
    Float(std::min(high * GRAIN, length) - low * GRAIN));
}
