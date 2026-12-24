// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <numbers>

#include "melody.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::MELODY;

constexpr Whole REACH = 2;
constexpr Whole FEWEST = 3;
constexpr Float SLOW = 8.0f;
constexpr Float AGREED = 0.25f;
constexpr Float TURN = 2.0f * std::numbers::pi_v<Float>;

struct Fit {
  Float count = 0.0f, time = 0.0f, pitch = 0.0f, square = 0.0f, both = 0.0f;
};

auto sloped(const Vector<Float> &trace, Whole hop) -> Float {
  Fit fit;
  const Whole from = hop - std::min(hop, REACH);
  for (Whole at = from; at < std::min(trace.size(), hop + REACH + 1); ++at) {
    if (trace[at] <= 0.0f) continue;
    const Float time = Float(at) - Float(hop);
    fit.count += 1.0f;
    fit.time += time;
    fit.pitch += trace[at];
    fit.square += time * time;
    fit.both += time * trace[at];
  }
  if (fit.count < FEWEST) return 0.0f;
  return HOPS * (fit.count * fit.both - fit.time * fit.pitch) /
         (fit.count * fit.square - fit.time * fit.time);
}

}  // namespace

auto SOUND::MELODY::slopes(const Vector<Float> &trace) -> Vector<Float> {
  Vector<Float> slopes(trace.size(), 0.0f);
  for (Whole hop = 0; hop < trace.size(); ++hop)
    if (trace[hop] > 0.0f) slopes[hop] = ::sloped(trace, hop);
  return slopes;
}

auto SOUND::MELODY::tuned(
  const Vector<Float> &trace, const Vector<Float> &slopes) -> Float {
  Float east = 0.0f, north = 0.0f, count = 0.0f;
  for (Whole hop = 0; hop < trace.size(); ++hop) {
    if (trace[hop] <= 0.0f || std::abs(slopes[hop]) > SLOW) continue;
    east += std::cos(TURN * trace[hop]);
    north += std::sin(TURN * trace[hop]);
    count += 1.0f;
  }
  if (std::hypot(east, north) <= AGREED * count) return 0.0f;
  return std::atan2(north, east) / TURN;
}
