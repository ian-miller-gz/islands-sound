// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.steps.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
using SHEET::Chord;

constexpr Integer STEM = 7, HALF = 2;

auto leaning(const Chord &chord, Integer middle) -> Integer {
  const Integer over = middle - chord.heads.front().seat;
  const Integer under = chord.heads.back().seat - middle;
  return over - under;
}

auto middled(const SHEET::Stave &stave) -> Integer {
  return stave.top + SHEET::SPAN / ::HALF;
}

void turned(
  SHEET::Measure &measure, const Vector<SHEET::Stave> &staves, Flag drums) {
  std::map<Whole, Integer> groups;
  for (const Chord &chord : measure.chords) {
    if (chord.rest || chord.group == NONE) continue;
    const Integer lean = ::leaning(chord, ::middled(staves[chord.staff]));
    Integer &held = groups[chord.group];
    if (std::abs(lean) > std::abs(held)) held = lean;
  }
  for (Chord &chord : measure.chords) {
    if (chord.rest) continue;
    if (drums || chord.paired) {
      chord.down = chord.voice != 0;
      continue;
    }
    const Integer lean = chord.group != NONE
                           ? groups[chord.group]
                           : ::leaning(chord, ::middled(staves[chord.staff]));
    chord.down = lean >= 0;
  }
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::stemmed(
  Measure &measure, const Vector<Stave> &staves, Flag drums) {
  ::turned(measure, staves, drums);
  measure.high = staves.front().top;
  measure.low = staves.back().top + SPAN;
  for (const Chord &chord : measure.chords) {
    if (chord.rest) continue;
    const Integer high = chord.heads.front().seat,
                  low = chord.heads.back().seat;
    const Flag stem = chord.piece.base < STEMLESS;
    measure.high =
      std::min(measure.high, stem && !chord.down ? high - ::STEM : high);
    measure.low =
      std::max(measure.low, stem && chord.down ? low + ::STEM : low);
  }
}
