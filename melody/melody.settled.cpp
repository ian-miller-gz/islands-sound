// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "melody.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::MELODY;

constexpr Float STILL = 16.0f;
constexpr Float NEAR = 0.7f;
constexpr Whole SETTLED = 5;
constexpr Float SAME = 0.5f;

auto steady(
  const Piece &piece, const Vector<Float> &trace, const Vector<Float> &slopes)
  -> Whole {
  Whole count = 0;
  for (Whole hop = piece.first; hop < piece.last; ++hop)
    if (
      trace[hop] > 0.0f && std::abs(slopes[hop]) < STILL &&
      std::abs(trace[hop] - piece.pitch) < NEAR)
      ++count;
  return count;
}

auto crossed(
  const Piece &gone, const Piece &one, const Piece &two,
  const Vector<Float> &trace) -> Whole {
  Float cost = 0.0f, least = 0.0f;
  Whole at = gone.first;
  for (Whole hop = gone.first; hop < gone.last; ++hop) {
    if (trace[hop] <= 0.0f) continue;
    cost += std::abs(trace[hop] - one.pitch) - std::abs(trace[hop] - two.pitch);
    if (cost >= least) continue;
    least = cost;
    at = hop + 1;
  }
  return at;
}

void dissolved(Vector<Piece> &pieces, Whole gone, const Vector<Float> &trace) {
  const Whole last = pieces.size() - 1;
  if (gone == 0)
    pieces[1].first = pieces[0].first;
  else if (gone == last)
    pieces[gone - 1].last = pieces[gone].last;
  else
    pieces[gone - 1].last = pieces[gone + 1].first =
      ::crossed(pieces[gone], pieces[gone - 1], pieces[gone + 1], trace);
  pieces.erase(pieces.begin() + gone);
}

void joined(Vector<Piece> &pieces) {
  for (Whole at = 1; at < pieces.size();)
    if (std::abs(pieces[at].pitch - pieces[at - 1].pitch) < SAME) {
      pieces[at - 1].last = pieces[at].last;
      pieces.erase(pieces.begin() + at);
    } else
      ++at;
}

}  // namespace

void SOUND::MELODY::settled(
  Vector<Piece> &pieces, const Vector<Float> &trace,
  const Vector<Float> &slopes) {
  while (pieces.size() > 1) {
    Whole least = 0, fewest = SETTLED;
    for (Whole at = 0; at < pieces.size(); ++at) {
      const Whole count = ::steady(pieces[at], trace, slopes);
      if (count >= fewest) continue;
      fewest = count;
      least = at;
    }
    if (fewest == SETTLED) return;
    ::dissolved(pieces, least, trace);
    ::joined(pieces);
  }
}

auto SOUND::MELODY::held(
  const Piece &piece, const Vector<Float> &trace, const Vector<Float> &slopes)
  -> Float {
  Vector<Float> still, all;
  for (Whole hop = piece.first; hop < piece.last; ++hop) {
    if (trace[hop] <= 0.0f) continue;
    all.push_back(trace[hop]);
    if (std::abs(slopes[hop]) < STILL) still.push_back(trace[hop]);
  }
  Vector<Float> &read = still.size() >= SETTLED ? still : all;
  if (read.empty()) return piece.pitch;
  const auto middle = read.begin() + read.size() / 2;
  std::ranges::nth_element(read, middle);
  return *middle;
}
