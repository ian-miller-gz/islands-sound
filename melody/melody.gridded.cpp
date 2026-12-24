// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "melody.internal.hpp"

namespace {
using namespace SOUND;

constexpr Whole QUARTERS = 4, MOST = 3;

auto near(Whole at, Whole grid) -> Whole {
  return (at + grid / 2) / grid * grid;
}

auto opened(Whole at, Whole floor, Whole grid) -> Whole {
  const Whole start = std::max(::near(at, grid), floor);
  return start > at + grid * MOST / QUARTERS ? NONE : start;
}

}  // namespace

auto SOUND::MELODY::gridded(const Vector<Note> &notes, Whole opens, Whole grid)
  -> Vector<Note> {
  Vector<Note> laid;
  Whole floor = (opens + grid - 1) / grid * grid;
  Whole ended = 0;
  for (const Note &note : notes) {
    const Whole start = ::opened(note.at, floor, grid);
    if (start == NONE) continue;
    if (!laid.empty() && note.at < ended + grid)
      laid.back().length = start - laid.back().at;
    ended = note.at + note.length;
    laid.push_back(note);
    laid.back().at = start;
    laid.back().length = std::max(::near(ended, grid), start + grid) - start;
    floor = start + grid;
  }
  return laid;
}
