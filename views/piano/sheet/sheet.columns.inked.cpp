// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../piano.heads.hpp"
#include "sheet.columns.hpp"
#include "sheet.ratios.hpp"
#include "sheet.steps.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace RATIO = SOUND::VIEWS::ROLL::SHEET::RATIO;
using SHEET::Chord;
using SHEET::Column;

constexpr Float RESTS[] = {0.52f, 0.53f, 0.66f, 0.81f};
constexpr Float BARRED = 0.575f, SPOT = 0.19f, ROUND = 1.03f;

void rested(Column &column, const Chord &chord) {
  const Float half = chord.piece.base > PULSES
                       ? ::BARRED
                       : ::RESTS[std::min(chord.flags, SHEET::RANKS)];
  const Whole dots = chord.piece.dots;
  const Float last =
    RATIO::REST + RATIO::DOT + Float(dots) * RATIO::POINT - RATIO::POINT;
  column.west = std::max(column.west, half);
  column.east = std::max(column.east, dots == 0 ? half : last + ::SPOT);
}

void headed(Column &column, const Chord &chord, Float half, Flag soft) {
  for (const SHEET::Head &head : chord.heads) {
    if (soft && head.loud != ROLL::HEADS::SOFT) continue;
    const Float flip = head.flipped ? RATIO::FLIP : 0.0f;
    const Float middle = chord.aside + (chord.down ? -flip : flip);
    column.west = std::max(column.west, half - middle);
    column.east = std::max(column.east, half + middle);
  }
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::inked(Measure &measure, Flag drums) {
  for (Column &column : measure.columns)
    column.west = column.east = RATIO::HEAD;
  for (const Chord &chord : measure.chords) {
    if (chord.full) continue;
    Column &column = measure.columns[chord.column];
    if (chord.rest) {
      ::rested(column, chord);
      continue;
    }
    column.west = std::max(column.west, column.left);
    column.east = std::max(column.east, column.right);
    const Flag open = chord.piece.base >= STEMLESS;
    ::headed(column, chord, open ? RATIO::OPEN : RATIO::HEAD, false);
    if (drums) ::headed(column, chord, ::ROUND, true);
  }
}
