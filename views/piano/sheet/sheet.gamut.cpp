// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.gamut.hpp"

#include <deque>

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace STAFF = SOUND::VIEWS::ROLL::STAFF;

constexpr Integer LETTERS = SHEET::LETTERS;
constexpr Integer NATURAL[LETTERS] = {0, 2, 4, 5, 7, 9, 11};
constexpr Whole SHARPS[LETTERS] = {3, 0, 4, 1, 5, 2, 6};
constexpr Whole PITCHES = 128;
constexpr Integer OCTAVE = 1;

struct Kept {
  Key key;
  SHEET::Gamut gamut;
};

std::deque<Kept> kept;

auto risen(Integer place) -> Integer {
  return STAFF::REFERENCE - place + ::OCTAVE * ::LETTERS;
}

auto lettered(Integer place) -> Whole {
  return Whole((::risen(place) % ::LETTERS + ::LETTERS) % ::LETTERS);
}

auto sounded(Integer place) -> Integer {
  const Integer letter = Integer(::lettered(place));
  const Integer octave = (::risen(place) - letter) / ::LETTERS;
  return octave * Integer(CLASSES) + ::NATURAL[letter];
}

void wear(Integer (&worn)[LETTERS], Integer fifths) {
  std::ranges::fill(worn, 0);
  for (Integer nth = 0; nth < std::abs(fifths); ++nth)
    worn[::SHARPS[fifths > 0 ? nth : ::LETTERS - 1 - nth]] =
      fifths > 0 ? 1 : -1;
}

auto modal(const SHEET::Gamut &made, const Key &key) -> Integer {
  Integer worn[LETTERS] = {};
  Whole held = 0;
  for (Whole pitch = CLASSES; pitch < 2 * CLASSES; ++pitch)
    if (SCORE::degree(key, pitch) != NONE)
      worn[::lettered(made.place[pitch])] = made.bent[pitch], ++held;
  if (held != SHEET::LETTERS) return SHEET::fifths(key);
  Integer tried[LETTERS] = {};
  for (Integer count = -::LETTERS; count <= ::LETTERS; ++count) {
    ::wear(tried, count);
    if (std::ranges::equal(tried, worn)) return count;
  }
  return SHEET::fifths(key);
}

auto placed(const Key &key, Whole pitch) -> Integer {
  const SCORE::Spelling one = SCORE::spelled(key, pitch);
  const Integer natural = Integer(pitch) - one.bend;
  const Integer octave = (natural + Integer(CLASSES)) / Integer(CLASSES) - 2;
  return STAFF::REFERENCE - octave * ::LETTERS - Integer(one.letter);
}

auto spelt(const Key &key) -> SHEET::Gamut {
  SHEET::Gamut made;
  for (Whole pitch = 0; pitch < ::PITCHES; ++pitch) {
    made.place[pitch] = ::placed(key, pitch);
    made.bent[pitch] = Integer(pitch) - ::sounded(made.place[pitch]);
  }
  made.fifths = ::modal(made, key);
  ::wear(made.worn, made.fifths);
  return made;
}

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::gamut(const Key &key) -> const Gamut & {
  for (const Kept &one : ::kept)
    if (one.key.tonic == key.tonic && one.key.scale == key.scale)
      return one.gamut;
  ::kept.push_back({key, ::spelt(key)});
  return ::kept.back().gamut;
}

auto SOUND::VIEWS::ROLL::SHEET::natural(const Key &key, Integer place)
  -> Whole {
  const Integer highest = ::sounded(place) + gamut(key).worn[::lettered(place)];
  return Whole(std::clamp<Integer>(highest, 0, ::PITCHES - 1));
}

auto SOUND::VIEWS::ROLL::SHEET::worn(const Gamut &gamut, Integer place)
  -> Integer {
  return gamut.worn[::lettered(place)];
}
