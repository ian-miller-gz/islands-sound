// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdlib>

#include "score.letters.hpp"

namespace {
using namespace SOUND;
using SCORE::Lettered;
using SCORE::LETTERS;

constexpr Whole NATURAL[LETTERS] = {0, 2, 4, 5, 7, 9, 11};
constexpr Integer FAR = 100;
constexpr Whole THIRD = 4;
constexpr STRING::Hot MAJOR = "major", MINOR = "minor";

auto whole(const Key &key) -> Key {
  Whole count = 0;
  for (Whole pitch = 0; pitch < CLASSES; ++pitch)
    count += Whole(SCORE::degree(key, pitch) != NONE);
  if (count == 0 || count == LETTERS) return key;
  const Flag major = SCORE::degree(key, key.tonic + ::THIRD) != NONE;
  return {key.at, key.tonic, major ? ::MAJOR : ::MINOR};
}

auto signs(const Lettered &scale, Whole first) -> Integer {
  Integer count = 0;
  for (Whole degree = 0; degree < LETTERS; ++degree)
    count +=
      std::abs(SCORE::bent((first + degree) % LETTERS, scale.classes[degree]));
  return count;
}

}  // namespace

auto SOUND::SCORE::bent(Whole letter, Whole pitch) -> Integer {
  const Integer half = Integer(CLASSES / 2);
  const Integer off = Integer(pitch % CLASSES) - Integer(::NATURAL[letter]);
  if (off > half) return off - Integer(CLASSES);
  return off < -half ? off + Integer(CLASSES) : off;
}

auto SOUND::SCORE::lettered(const Key &named) -> Lettered {
  const Key key = ::whole(named);
  Lettered scale;
  for (Whole away = 0; away < CLASSES; ++away)
    if (const Whole step = degree(key, key.tonic + away); step != NONE)
      scale.classes[step - 1] = (key.tonic + away) % CLASSES;
  Integer least = ::FAR;
  if (degree(key, key.tonic) == NONE) return scale;
  for (Whole letter = 0; letter < LETTERS; ++letter) {
    if (std::abs(bent(letter, key.tonic)) > 1) continue;
    if (const Integer count = ::signs(scale, letter); count < least)
      least = count, scale.first = letter;
  }
  return scale;
}
