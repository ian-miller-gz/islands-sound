// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "melody.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::MELODY;

constexpr Float CUT = 6.0f;
constexpr Float FAR = 2.0f;
constexpr Float FAST = 12.0f;

struct Grid {
  Float low = 0.0f;
  Vector<Float> costs;
  Vector<Vector<Whole>> from;
};

auto laid(const Piece &run, const Vector<Float> &trace, Float tuning) -> Grid {
  Float low = 0.0f, high = 0.0f;
  for (Whole hop = run.first; hop < run.last; ++hop) {
    if (trace[hop] <= 0.0f) continue;
    low = low <= 0.0f ? trace[hop] : std::min(low, trace[hop]);
    high = std::max(high, trace[hop]);
  }
  Grid grid{.low = std::round(low - tuning) + tuning, .costs = {}, .from = {}};
  const Whole rungs = Whole(std::lround(high - grid.low)) + 1;
  grid.costs.assign(rungs, 0.0f);
  return grid;
}

void walked(Grid &grid, Float pitch, Float slope) {
  const Whole least = std::ranges::min_element(grid.costs) - grid.costs.begin();
  const Float cut = grid.costs[least] + CUT;
  const Float weight =
    pitch > 0.0f ? 1.0f / (1.0f + slope * slope / (FAST * FAST)) : 0.0f;
  Vector<Whole> &from = grid.from.emplace_back(grid.costs.size());
  for (Whole rung = 0; rung < grid.costs.size(); ++rung) {
    from[rung] = grid.costs[rung] <= cut ? rung : least;
    const Float off = std::abs(pitch - grid.low - Float(rung));
    grid.costs[rung] =
      std::min(grid.costs[rung], cut) + weight * std::min(off, FAR);
  }
}

}  // namespace

auto SOUND::MELODY::stepped(
  const Piece &run, const Vector<Float> &trace, const Vector<Float> &slopes,
  Float tuning) -> Vector<Piece> {
  Grid grid = ::laid(run, trace, tuning);
  for (Whole hop = run.first; hop < run.last; ++hop)
    ::walked(grid, trace[hop], slopes[hop]);
  Whole rung = std::ranges::min_element(grid.costs) - grid.costs.begin();
  Vector<Piece> pieces{{.first = run.first, .last = run.last}};
  for (Whole hop = run.last; hop-- > run.first;) {
    pieces.back().first = hop;
    pieces.back().pitch = grid.low + Float(rung);
    const Whole from = grid.from[hop - run.first][rung];
    if (from != rung && hop > run.first)
      pieces.push_back({.first = run.first, .last = hop});
    rung = from;
  }
  std::ranges::reverse(pieces);
  return pieces;
}
