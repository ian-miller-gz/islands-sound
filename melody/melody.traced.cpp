// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <limits>

#include "melody.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::MELODY;

constexpr Float REST = 0.24f;
constexpr Float TURN = 0.12f;
constexpr Float LEAP = 0.02f, FAR = 0.3f;
constexpr Float UNDER = 38.0f;
constexpr Float SILENT = -66.0f;
constexpr Float LOUD = 0.95f;

struct Step {
  Float pitch = 0.0f, cost = 0.0f;
  Whole from = 0;
};

using Steps = Vector<Vector<Step>>;

auto gate(Vector<Float> level) -> Float {
  if (level.empty()) return SILENT;
  const auto loud = level.begin() + Whole(Float(level.size() - 1) * LOUD);
  std::ranges::nth_element(level, loud);
  return std::max(*loud - UNDER, SILENT);
}

auto leapt(const Step &one, const Step &two) -> Float {
  if ((one.pitch > 0.0f) != (two.pitch > 0.0f)) return TURN;
  return std::min(LEAP * std::abs(one.pitch - two.pitch), FAR);
}

void joined(const Vector<Step> &before, Step &step) {
  Float least = std::numeric_limits<Float>::max();
  for (Whole from = 0; from < before.size(); ++from) {
    const Float cost = before[from].cost + ::leapt(before[from], step);
    if (cost >= least) continue;
    least = cost;
    step.from = from;
  }
  if (!before.empty()) step.cost += least;
}

auto stepped(const Vector<Dip> &dips, const Vector<Step> &before)
  -> Vector<Step> {
  Vector<Step> steps{{.pitch = 0.0f, .cost = REST}};
  for (const Dip &dip : dips)
    steps.push_back({.pitch = dip.pitch, .cost = dip.cost});
  for (Step &step : steps) ::joined(before, step);
  const Float least = std::ranges::min(steps, {}, &Step::cost).cost;
  for (Step &step : steps) step.cost -= least;
  return steps;
}

auto walked(const Steps &steps) -> Vector<Float> {
  Vector<Float> trace(steps.size(), 0.0f);
  if (steps.empty()) return trace;
  Whole at = std::ranges::min_element(steps.back(), {}, &Step::cost) -
             steps.back().begin();
  for (Whole hop = steps.size(); hop-- > 0;) {
    trace[hop] = steps[hop][at].pitch;
    at = steps[hop][at].from;
  }
  return trace;
}

}  // namespace

auto SOUND::MELODY::traced(
  const Vector<Vector<Dip>> &dips, const Levels &levels) -> Vector<Float> {
  const Float gate = ::gate(levels.full);
  Steps steps;
  steps.reserve(dips.size());
  for (Whole hop = 0; hop < dips.size(); ++hop) {
    const Flag heard = levels.full[hop * GRAINS] > gate;
    steps.push_back(
      ::stepped(
        heard ? dips[hop] : Vector<Dip>{},
        hop == 0 ? Vector<Step>{} : steps[hop - 1]));
  }
  return ::walked(steps);
}
