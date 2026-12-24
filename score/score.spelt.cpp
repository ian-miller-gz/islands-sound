// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "score.letters.hpp"

namespace {
using namespace SOUND;
using SCORE::bent;
using SCORE::Lettered;
using SCORE::LETTERS;
using SCORE::Spelling;

constexpr STRING::Hot NAMES[LETTERS] = {"C", "D", "E", "F", "G", "A", "B"};
constexpr STRING::Hot SIGNS[] = {"bb", "b", "", "#", "##"};
constexpr Integer PLAIN = 2;

auto leaning(const Lettered &scale) -> Integer {
  Integer lean = 0;
  for (Whole degree = 0; scale.first != NONE && degree < LETTERS; ++degree)
    lean += bent((scale.first + degree) % LETTERS, scale.classes[degree]);
  return lean < 0 ? -1 : 1;
}

auto strayed(const Lettered &scale, Whole pitch) -> Spelling {
  for (Whole letter = 0; letter < LETTERS; ++letter)
    if (bent(letter, pitch) == 0) return {letter, 0};
  if (scale.first != NONE && (pitch + 1) % CLASSES == scale.classes[0]) {
    const Whole under = (scale.first + LETTERS - 1) % LETTERS;
    return {under, bent(under, pitch)};
  }
  const Integer lean = ::leaning(scale);
  for (Whole letter = 0; letter < LETTERS; ++letter)
    if (bent(letter, pitch) == lean) return {letter, lean};
  return {};
}

}  // namespace

auto SOUND::SCORE::spelled(const Key &key, Whole pitch) -> Spelling {
  const Lettered scale = lettered(key);
  for (Whole degree = 0; scale.first != NONE && degree < LETTERS; ++degree)
    if (scale.classes[degree] == pitch % CLASSES) {
      const Whole letter = (scale.first + degree) % LETTERS;
      return {letter, bent(letter, pitch)};
    }
  return ::strayed(scale, pitch);
}

auto SOUND::SCORE::classed(const Key &key, Whole pitch) -> String {
  const Spelling one = spelled(key, pitch);
  return String(::NAMES[one.letter]) + ::SIGNS[one.bend + ::PLAIN];
}

auto SOUND::SCORE::named(const Key &key, Whole pitch) -> String {
  const Integer natural = Integer(pitch) - spelled(key, pitch).bend;
  const Integer octave = (natural + Integer(CLASSES)) / Integer(CLASSES) - 2;
  return std::format("{}{}", classed(key, pitch), octave);
}

auto SOUND::SCORE::named(const Key &key) -> String {
  return std::format("{} {}", classed(key, key.tonic), key.scale);
}
