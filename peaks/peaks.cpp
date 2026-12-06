// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <limits>

#include "peaks.hpp"

namespace {
using namespace SOUND;
using PEAKS::GRAIN;
using PEAKS::Level;
using PEAKS::Peak;

constexpr Peak OPEN = {
  std::numeric_limits<Float>::max(), std::numeric_limits<Float>::lowest()};

auto fold(const Peak &peak, Float value) -> Peak {
  return {
    std::min(peak.least, value), std::max(peak.most, value),
    peak.power + value * value};
}

auto fold(const Peak &peak, const Peak &other, Float weight) -> Peak {
  return {
    std::min(peak.least, other.least), std::max(peak.most, other.most),
    peak.power + other.power * weight};
}

auto length(const Take &take) -> Whole {
  return take.lanes.empty() ? 0 : take.lanes[0].size();
}

auto grained(Whole frames) -> Whole { return (frames + GRAIN - 1) / GRAIN; }

auto weight(const Take &take, Whole grain, Whole length) -> Float {
  return Float(std::min(GRAIN, length - grain * GRAIN) * take.lanes.size());
}

auto mean(Peak peak, Float count) -> Peak {
  peak.power = count > 0.0f ? peak.power / count : 0.0f;
  return peak;
}

auto scan(const Take &take, Whole from, Whole to, Peak peak) -> Peak {
  for (const Vector<Float> &lane : take.lanes)
    for (Whole at = from; at < std::min(to, lane.size()); ++at)
      peak = ::fold(peak, lane[at]);
  return peak;
}

auto scan(const Take &take, const Level &level, Whole from, Whole to, Peak peak)
  -> Peak {
  const Whole length = ::length(take);
  for (Whole at = from; at < to; ++at)
    peak = ::fold(peak, level.grains[at], ::weight(take, at, length));
  return peak;
}

}  // namespace

auto SOUND::PEAKS::level(const Take &take) -> Level {
  const Whole frames = ::length(take);
  Level level;
  level.grains.assign(::grained(frames), ::OPEN);
  for (const Vector<Float> &lane : take.lanes)
    for (Whole at = 0; at < std::min(frames, lane.size()); ++at)
      level.grains[at / GRAIN] = ::fold(level.grains[at / GRAIN], lane[at]);
  for (Whole at = 0; at < level.grains.size(); ++at)
    level.grains[at] = ::mean(level.grains[at], ::weight(take, at, frames));
  return level;
}

auto SOUND::PEAKS::peak(
  const Take &take, const Level &level, Whole from, Whole frames) -> Peak {
  const Whole length = ::length(take);
  const Whole begin = std::min(from, length);
  const Whole end = begin + std::min(frames, length - begin);
  if (begin >= end) return {};
  const Float count = Float((end - begin) * take.lanes.size());
  const Whole low = ::grained(begin);
  const Whole high = std::min(
    end == length ? ::grained(length) : end / GRAIN, level.grains.size());
  if (low >= high) return ::mean(::scan(take, begin, end, ::OPEN), count);
  const Peak head = ::scan(take, begin, low * GRAIN, ::OPEN);
  const Peak body = ::scan(take, level, low, high, head);
  return ::mean(::scan(take, std::min(high * GRAIN, end), end, body), count);
}
