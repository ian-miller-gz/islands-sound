// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "melody.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::MELODY;

constexpr Whole EARLY = 4 * GRAINS;
constexpr Whole RISING = 12 * GRAINS;
constexpr Float RISE = 9.0f, FALL = 20.0f;
constexpr Float LOUD = 0.8f;
constexpr Whole FRAMES = GRAIN * DOWN;

struct Reach {
  Whole from = 0, to = 0;
};

auto level(const Vector<Float> &levels, const Reach &reach) -> Float {
  Vector<Float> read(levels.begin() + reach.from, levels.begin() + reach.to);
  if (read.empty()) return 0.0f;
  const auto loud = read.begin() + Whole(Float(read.size() - 1) * LOUD);
  std::ranges::nth_element(read, loud);
  return *loud;
}

auto opened(const Vector<Float> &levels, const Reach &reach) -> Whole {
  const Whole to = std::min(reach.to, reach.from + RISING);
  const auto peak =
    std::max_element(levels.begin() + reach.from, levels.begin() + to);
  Whole at = peak - levels.begin();
  const Whole least = reach.from - std::min(reach.from, EARLY);
  while (at > least && levels[at - 1] > *peak - RISE) --at;
  return at;
}

auto closed(const Vector<Float> &levels, const Reach &reach, Float loud)
  -> Whole {
  Whole at = reach.to;
  while (at > reach.from + 1 && levels[at - 1] < loud - FALL) --at;
  return at;
}

}  // namespace

auto SOUND::MELODY::edged(const Piece &piece, const Levels &levels) -> Sung {
  const Vector<Float> &full = levels.full;
  const Reach reach = {
    std::min(piece.first * GRAINS, full.size()),
    std::min(piece.last * GRAINS, full.size())};
  const Float loud = ::level(full, reach);
  const Whole from = piece.struck ? ::opened(full, reach) : reach.from;
  const Whole to = std::max(::closed(full, reach, loud), from + 1);
  return {
    .at = from * FRAMES,
    .frames = (to - from) * FRAMES,
    .pitch = piece.pitch,
    .level = loud};
}
