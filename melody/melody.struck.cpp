// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "melody.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::MELODY;

constexpr Whole AROUND = 18 * GRAINS;
constexpr Whole LEAST = 7 * GRAINS;
constexpr Float FULL = 6.0f, BOTH = 8.0f;

struct Dent {
  Float full = 0.0f, upper = 0.0f;
};

auto dent(const Vector<Float> &level, Whole from, Whole at, Whole to) -> Float {
  const Float west =
    *std::max_element(level.begin() + from, level.begin() + at + 1);
  const Float east = *std::max_element(level.begin() + at, level.begin() + to);
  return std::min(west, east) - level[at];
}

auto lowest(const Vector<Float> &level, Whole from, Whole at, Whole to)
  -> Flag {
  return std::min_element(level.begin() + from, level.begin() + to) ==
         level.begin() + at;
}

auto dented(const Levels &levels, Whole from, Whole at, Whole to) -> Flag {
  const Whole west = at - std::min(at - from, AROUND);
  const Whole east = std::min(to, at + AROUND);
  const Whole near = at - std::min(at - from, LEAST);
  if (!::lowest(levels.full, near, at, std::min(to, at + LEAST))) return false;
  const Float full = ::dent(levels.full, west, at, east);
  const Float upper = ::dent(levels.upper, west, at, east);
  return full > FULL && full + upper > BOTH;
}

}  // namespace

auto SOUND::MELODY::struck(const Piece &piece, const Levels &levels)
  -> Vector<Piece> {
  Vector<Piece> pieces{piece};
  const Whole from = piece.first * GRAINS;
  const Whole to = std::min(piece.last * GRAINS, levels.full.size());
  for (Whole at = from + LEAST; at + LEAST < to; ++at) {
    if (!::dented(levels, from, at, to)) continue;
    const Whole hop = (at + GRAINS / 2) / GRAINS;
    if (hop <= pieces.back().first) continue;
    Piece next = pieces.back();
    next.first = pieces.back().last = hop;
    next.struck = true;
    pieces.push_back(next);
  }
  return pieces;
}
