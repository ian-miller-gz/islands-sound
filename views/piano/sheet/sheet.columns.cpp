// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.columns.hpp"
#include "sheet.steps.hpp"
#include "sheet.ratios.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace RATIO = SOUND::VIEWS::ROLL::SHEET::RATIO;
using SHEET::Chord;
using SHEET::Column;

constexpr Float FINEST = Float(PULSES / 8);

auto halved(const Chord &chord) -> Float {
  return chord.piece.base >= SHEET::STEMLESS ? RATIO::OPEN : RATIO::HEAD;
}

auto westward(const Chord &chord) -> Float {
  Float west = ::halved(chord);
  for (const SHEET::Head &head : chord.heads) {
    if (head.flipped && chord.down)
      west = std::max(west, RATIO::HEAD + RATIO::FLIP);
    if (head.sign == NONE) continue;
    const Float sign = head.bend + RATIO::SIGNS[head.sign];
    west = std::max(west, sign + chord.aside);
  }
  return west - chord.aside;
}

auto eastward(const Chord &chord) -> Float {
  Float east = ::halved(chord);
  for (const SHEET::Head &head : chord.heads)
    if (head.flipped && !chord.down) east = RATIO::HEAD + RATIO::FLIP;
  if (chord.piece.dots != 0)
    east += RATIO::DOT + Float(chord.piece.dots) * RATIO::POINT;
  if (chord.flags != 0 && chord.group == NONE && !chord.down)
    east = std::max(east, RATIO::FLAG);
  return east + chord.aside;
}

void widened(Column &column, const Chord &chord) {
  if (chord.full) return;
  const Float dots = Float(chord.piece.dots) * RATIO::POINT;
  const Float west = chord.rest ? RATIO::REST : ::westward(chord);
  const Float east = chord.rest ? RATIO::REST + dots : ::eastward(chord);
  column.left = std::max(column.left, west);
  column.right = std::max(column.right, east);
}

struct Mean {
  Whole sum = 0, count = 0;
};

void timed(SHEET::Measure &measure, const SHEET::Bar &bar) {
  Vector<Mean> means(measure.columns.size());
  for (const Chord &chord : measure.chords)
    if (chord.raw != NONE)
      means[chord.column].sum += chord.raw, ++means[chord.column].count;
  Whole last = bar.at;
  for (Whole at = 1; at < measure.columns.size(); ++at) {
    Column &column = measure.columns[at];
    const Mean &mean = means[at];
    const Whole raw =
      mean.count == 0 ? bar.at + column.at : mean.sum / mean.count;
    column.raw =
      std::clamp(raw, last + 1, std::max(last + 1, bar.at + bar.length - 1));
    last = column.raw;
  }
}

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::sprung(Whole pulses) -> Float {
  const Float doubled = std::log2(std::max(Float(pulses), ::FINEST) / ::FINEST);
  return RATIO::SPRING * std::pow(RATIO::GROWTH, doubled);
}

void SOUND::VIEWS::ROLL::SHEET::columned(
  Measure &measure, const Bar &bar, Flag drums) {
  measure.columns = moments(measure, bar);
  for (Chord &chord : measure.chords) {
    const auto held = std::ranges::lower_bound(
      measure.columns, chord.piece.at, {}, &Column::at);
    chord.column = Whole(held - measure.columns.begin());
    ::widened(*held, chord);
  }
  inked(measure, drums);
  turned(measure, bar);
  ::timed(measure, bar);
}
