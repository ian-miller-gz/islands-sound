// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "sheet.ink.hpp"
#include "sheet.ratios.hpp"
#include "sheet.rows.hpp"
#include "sheet.steps.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace INK = SOUND::VIEWS::ROLL::SHEET::INK;
namespace RATIO = SOUND::VIEWS::ROLL::SHEET::RATIO;
using SHEET::Chord;

constexpr Float WIDE = 1.15f, DEEP = 0.5f;
constexpr Integer HUNG = 2;
constexpr STRING::Hot SIGNS[] = {
  "\U0001D13D", "\U0001D13E", "\U0001D13F", "\U0001D140"};
constexpr INK::Cut CUTS[] = {
  {0.179f, 0.5005f}, {0.181f, 0.4995f}, {0.215f, 0.4995f}, {0.2505f, 0.4755f}};
constexpr STRING::Hot DOT = "\U0001D16D";
constexpr INK::Cut POINT = {0.047f, 0.278f};

void barred(const INK::Hand &hand, Float x, Integer seat, Flag hung) {
  const Float line = INK::down(hand.row, hung ? seat - ::HUNG : seat);
  const Float deep = ::DEEP * ROLL::SPACE, wide = ::WIDE * ROLL::SPACE;
  hand.page.blocks.push_back(
    {x - ROLL::HALF * wide, hung ? line : line - deep, wide, deep});
}

void dotted(const INK::Hand &hand, const Chord &chord, Float x, Integer seat) {
  for (Whole dot = 0; dot < chord.piece.dots; ++dot) {
    const Float along =
      (RATIO::REST + RATIO::DOT + Float(dot) * RATIO::POINT) * ROLL::SPACE;
    hand.page.glyphs.push_back(
      INK::set(
        ::DOT, ::POINT, x + along, INK::down(hand.row, seat - 1), INK::NOTE));
  }
}

auto centred(const SHEET::Sheet &sheet, Whole bar, Flag inside) -> Float {
  const SHEET::Measure &measure = sheet.measures[bar];
  const Float lead = inside ? SHEET::cleared(sheet, bar) : 0.0f;
  const Float middle = measure.x + lead + (measure.wide - lead) * ROLL::HALF;
  if (!measure.narrow) return middle;
  const Float kept =
    SHEET::reached(sheet, bar) + RATIO::PAD + ::WIDE * ROLL::HALF;
  const Float last = measure.x + measure.wide - kept * ROLL::SPACE;
  return std::min(middle, last);
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::INK::rests(const Hand &hand, Whole bar) {
  const Measure &measure = hand.sheet.measures[bar];
  for (const Chord &chord : measure.chords) {
    if (!chord.rest || chord.hushed) continue;
    const Integer seat = chord.seat;
    if (chord.full) {
      const Float x = ::centred(hand.sheet, bar, bar != hand.row.first);
      ::barred(hand, x, seat, true);
      continue;
    }
    const Float x = middle(measure, chord);
    if (chord.piece.base > PULSES)
      ::barred(hand, x, seat, chord.piece.base >= STEMLESS);
    else
      hand.page.glyphs.push_back(set(
        ::SIGNS[std::min(chord.flags, RANKS)],
        ::CUTS[std::min(chord.flags, RANKS)], x, down(hand.row, seat), NOTE));
    ::dotted(hand, chord, x, seat);
  }
}
