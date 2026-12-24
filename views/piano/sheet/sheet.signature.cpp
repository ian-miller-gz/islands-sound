// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.gamut.hpp"

namespace {
constexpr Integer MAJORS[] = {0, -5, 2, -3, 4, -1, 6, 1, -4, 3, -2, 5};
constexpr Whole RELATIVE = 3, THIRD = 4;
}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::fifths(const Key &key) -> Integer {
  if (SCORE::degree(key, key.tonic) == NONE) return 0;
  const Flag major = SCORE::degree(key, key.tonic + ::THIRD) != NONE;
  return ::MAJORS[(key.tonic + (major ? 0 : ::RELATIVE)) % CLASSES];
}

auto SOUND::VIEWS::ROLL::SHEET::signature(Whole nth, Flag flat) -> Integer {
  constexpr Integer SEATED[][LETTERS] = {
    {0, 3, -1, 2, 5, 1, 4}, {4, 1, 5, 2, 6, 3, 7}};
  return SEATED[flat][nth];
}
