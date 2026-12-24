// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "melody.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::MELODY;

constexpr Whole BRIDGED = 5;
constexpr Whole BESIDE = 4;
constexpr Float DROP = 7.0f;

auto loudest(const Vector<Float> &level, Whole from, Whole to) -> Float {
  return *std::max_element(
    level.begin() + from, level.begin() + std::min(to, level.size()));
}

auto softest(const Vector<Float> &level, Whole from, Whole to) -> Float {
  return *std::min_element(
    level.begin() + from, level.begin() + std::min(to, level.size()));
}

auto bridged(const Piece &one, const Piece &two, const Levels &levels) -> Flag {
  if (two.first - one.last > BRIDGED) return false;
  const Whole from = one.last * GRAINS, to = two.first * GRAINS;
  const Whole west = from - std::min(from, BESIDE * GRAINS);
  const Float beside = std::min(
    ::loudest(levels.full, west, from),
    ::loudest(levels.full, to, to + BESIDE * GRAINS));
  return ::softest(levels.full, from, to) > beside - DROP;
}

}  // namespace

auto SOUND::MELODY::runs(const Vector<Float> &trace, const Levels &levels)
  -> Vector<Piece> {
  Vector<Piece> runs;
  for (Whole hop = 0; hop < trace.size(); ++hop) {
    if (trace[hop] <= 0.0f) continue;
    Whole last = hop;
    while (last < trace.size() && trace[last] > 0.0f) ++last;
    const Piece run = {.first = hop, .last = last};
    if (!runs.empty() && ::bridged(runs.back(), run, levels))
      runs.back().last = last;
    else
      runs.push_back(run);
    hop = last;
  }
  return runs;
}
