// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <iterator>
#include <utility>

#include "melody.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::MELODY;

constexpr Float TAPS[] = {-0.03125f, 0.0f, 0.28125f, 0.5f,
                          0.28125f,  0.0f, -0.03125f};
constexpr Whole REACH = std::size(TAPS) / 2;
constexpr Float RUMBLE = 0.99f;
constexpr Whole PASSES = 2;
constexpr Float SPREAD = 0.01f;
constexpr Float DECIBELS = 10.0f;
constexpr Float FLOOR = 1.0e-12f;

auto mixed(const Vector<Vector<Float>> &lanes) -> Vector<Float> {
  Whole frames = 0;
  for (const auto &lane : lanes) frames = std::max(frames, lane.size());
  Vector<Float> mono(frames, 0.0f);
  for (const auto &lane : lanes)
    for (Whole at = 0; at < lane.size(); ++at)
      mono[at] += lane[at] / Float(lanes.size());
  return mono;
}

auto halved(const Vector<Float> &lane) -> Vector<Float> {
  Vector<Float> half(lane.size() / DOWN, 0.0f);
  for (Whole at = 0; at < half.size(); ++at)
    for (Whole tap = 0; tap < std::size(TAPS); ++tap) {
      const Whole read = at * DOWN + tap;
      if (read >= REACH && read - REACH < lane.size())
        half[at] += TAPS[tap] * lane[read - REACH];
    }
  return half;
}

void risen(Vector<Float> &lane) {
  Float before = 0.0f, out = 0.0f;
  for (Float &sample : lane) {
    out = RUMBLE * (out + sample - before);
    before = std::exchange(sample, out);
  }
}

void spread(Vector<Float> &lane, Whole reach) {
  Vector<Exact> sums(lane.size() + 1, 0.0);
  for (Whole at = 0; at < lane.size(); ++at) sums[at + 1] = sums[at] + lane[at];
  for (Whole at = 0; at < lane.size(); ++at) {
    const Whole from = at > reach / 2 ? at - reach / 2 : 0;
    const Whole to = std::min(lane.size(), at + reach / 2);
    lane[at] = Float((sums[to] - sums[from]) / Exact(reach));
  }
}

auto levelled(Vector<Float> lane) -> Vector<Float> {
  for (Float &sample : lane) sample *= sample;
  for (Whole pass = 0; pass < PASSES; ++pass)
    ::spread(lane, Whole(SPREAD * SAMPLED));
  Vector<Float> level;
  for (Whole at = 0; at < lane.size(); at += GRAIN)
    level.push_back(DECIBELS * std::log10(std::max(lane[at], 0.0f) + FLOOR));
  return level;
}

}  // namespace

auto SOUND::MELODY::sifted(const Vector<Vector<Float>> &lanes)
  -> Vector<Float> {
  Vector<Float> mono = ::halved(::mixed(lanes));
  for (Whole pass = 0; pass < PASSES; ++pass) ::risen(mono);
  return mono;
}

auto SOUND::MELODY::levels(const Vector<Float> &mono) -> Levels {
  Vector<Float> upper(mono.size(), 0.0f);
  for (Whole at = PASSES; at < mono.size(); ++at)
    upper[at] = mono[at] - mono[at - 1] - (mono[at - 1] - mono[at - PASSES]);
  return {.full = ::levelled(mono), .upper = ::levelled(std::move(upper))};
}
