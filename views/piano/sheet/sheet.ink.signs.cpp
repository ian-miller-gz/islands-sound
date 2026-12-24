// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.bars.hpp"
#include "sheet.gamut.hpp"
#include "sheet.ink.cuts.hpp"
#include "sheet.ink.hpp"
#include "sheet.ratios.hpp"
#include "sheet.rows.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace INK = SOUND::VIEWS::ROLL::SHEET::INK;
namespace RATIO = SOUND::VIEWS::ROLL::SHEET::RATIO;
namespace SIGN = SOUND::VIEWS::ROLL::STAFF::SIGN;

constexpr Float ADVANCE = 0.5172f, RISE = 0.6263f, TWO = 2.0f;
constexpr Integer OCTAVES = 14, HALFWAY = 4;

auto keyed(const INK::Hand &hand, Integer fifths, Flag lifted, Float x)
  -> Float {
  const Flag flat = fifths < 0;
  const Whole count = Whole(std::abs(fifths));
  const Whole sign = lifted ? SIGN::NATURAL : (flat ? SIGN::FLAT : SIGN::SHARP);
  for (const SHEET::Stave &stave : hand.sheet.staves)
    for (Whole nth = 0; nth < count; ++nth) {
      const Integer low =
        stave.clef == SHEET::CLEF::BASS ? ::OCTAVES - SHEET::BASS : 0;
      const Integer seat = stave.top + SHEET::signature(nth, flat) + low;
      const Float along = (Float(nth) + ROLL::HALF) * RATIO::BENT * ROLL::SPACE;
      hand.page.glyphs.push_back(
        INK::set(
          SIGN::GLYPHS[sign], INK::SIGNS[sign], x + along,
          INK::down(hand.row, seat), INK::NOTE));
    }
  return x + Float(count) * RATIO::BENT * ROLL::SPACE;
}

auto rekeyed(const INK::Hand &hand, const Key &was, const Key &now, Float x)
  -> Float {
  const Integer fifths = SHEET::gamut(now).fifths;
  const Integer lifted = SHEET::gamut(was).fifths;
  return ::keyed(hand, fifths == 0 ? lifted : fifths, fifths == 0, x);
}

void metred(const INK::Hand &hand, const SHEET::Bar &bar, Float x) {
  const Float size = ::TWO * ROLL::SPACE / ::RISE;
  const Float centre = x + (RATIO::SIGNED + SHEET::stamped(bar)) * ROLL::SPACE;
  const String digits[] = {
    std::to_string(bar.numerator), std::to_string(bar.denominator)};
  for (const SHEET::Stave &stave : hand.sheet.staves)
    for (Integer half = 0; half < 2; ++half) {
      const Float wide = Float(digits[half].size()) * ::ADVANCE * size;
      const Float y =
        INK::down(hand.row, stave.top + ::HALFWAY + half * ::HALFWAY);
      hand.page.glyphs.push_back(
        {digits[half], centre - ROLL::HALF * wide, y, size, INK::NOTE});
    }
}

void turned(const INK::Hand &hand, Whole bar, Float from) {
  const SHEET::Bar &one = hand.sheet.bars[bar];
  Float x = from + RATIO::SIGNED * ROLL::SPACE;
  if (one.keyed)
    x = ::rekeyed(hand, SHEET::closing(hand.sheet.bars[bar - 1]), one.key, x);
  if (one.metred) ::metred(hand, one, x + RATIO::SIGNED * ROLL::SPACE);
}

void inner(const INK::Hand &hand, Whole at) {
  const SHEET::Bar &bar = hand.sheet.bars[at];
  for (const SHEET::Column &column : hand.sheet.measures[at].columns) {
    if (!column.turned) continue;
    const Float x = column.x + (ROLL::HALF - column.left) * ROLL::SPACE;
    ::rekeyed(
      hand, SHEET::standing(bar, column.at - 1),
      SHEET::standing(bar, column.at), x);
  }
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::INK::signs(const Hand &hand) {
  const Bar &first = hand.sheet.bars[hand.row.first];
  clefs(hand);
  const Float from = west(hand) + (RATIO::CLEF + aired(first)) * SPACE;
  const Float x = ::keyed(hand, gamut(first.key).fifths, false, from);
  if (first.metred) ::metred(hand, first, x + RATIO::SIGNED * SPACE);
  for (Whole bar = hand.row.first; bar < hand.row.last; ++bar) {
    if (bar != hand.row.first) ::turned(hand, bar, hand.sheet.measures[bar].x);
    ::inner(hand, bar);
  }
  if (warned(hand.sheet, hand.row) == 0.0f) return;
  const Measure &last = hand.sheet.measures[hand.row.last - 1];
  ::turned(hand, hand.row.last, last.x + last.wide);
}
