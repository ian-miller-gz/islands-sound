// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.steps.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
using SHEET::Chord;

constexpr Integer LIFT = 4, CLEAR = 5, TALL = 3, LINE = 2;

auto middled(const SHEET::Stave &stave) -> Integer {
  return stave.top + SHEET::SPAN / ::LINE;
}

auto facing(const SHEET::Measure &measure, const Chord &rest) -> const Chord * {
  for (const Chord &one : measure.chords)
    if (one.staff == rest.staff && one.voice != rest.voice)
      if (one.column == rest.column && !one.full) return &one;
  return nullptr;
}

auto cleared(const Chord &rest, const Chord *other, Integer middle) -> Integer {
  const Flag upper = rest.voice == 0;
  Integer seat = middle + (upper ? -::LIFT : ::LIFT);
  if (other == nullptr || other->rest) return seat;
  const Integer edge = upper ? other->heads.front().seat - ::CLEAR
                             : other->heads.back().seat + ::CLEAR;
  while (upper ? seat > edge : seat < edge) seat += upper ? -::LINE : ::LINE;
  return seat;
}

void settle(SHEET::Measure &measure, Chord &rest, Integer middle) {
  const Chord *other = ::facing(measure, rest);
  const Flag twin =
    other != nullptr && other->rest && other->piece.run == rest.piece.run;
  rest.hushed = twin && rest.voice != 0;
  rest.seat = !rest.paired || twin ? middle : ::cleared(rest, other, middle);
  measure.high = std::min(measure.high, rest.seat - ::TALL);
  measure.low = std::max(measure.low, rest.seat + ::TALL);
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::settled(
  Measure &measure, const Vector<Stave> &staves) {
  for (Chord &chord : measure.chords)
    if (chord.rest) ::settle(measure, chord, ::middled(staves[chord.staff]));
}
