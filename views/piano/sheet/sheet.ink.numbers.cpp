// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.ink.hpp"
#include "sheet.ratios.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace INK = SOUND::VIEWS::ROLL::SHEET::INK;
namespace RATIO = SOUND::VIEWS::ROLL::SHEET::RATIO;
namespace WEIGHTS = SOUND::VIEWS::ROLL::WEIGHTS;

constexpr Float NUMBER = 0.947f, ADVANCE = 0.5172f, GAP = 0.2f;
constexpr Float LEAST = 10.0f;
constexpr Integer OVER = 1, TALL = 3;

auto sized(Float size) -> Float {
  const Float least = ::LEAST / (ROLL::scaled() * size);
  return std::max(RATIO::LETTER * ROLL::SPACE, least);
}

auto western(
  const SHEET::Measure &measure, const SHEET::Chord &chord,
  const SHEET::Head &head, Integer top) -> Float {
  if (head.sign != NONE)
    return INK::bent(measure, chord, head) -
           RATIO::SIGNS[head.sign] * ROLL::SPACE;
  const Float reach = head.seat < top - 1 ? WEIGHTS::REACH : 0.0f;
  return INK::middle(measure, chord, head) -
         (RATIO::HEAD + reach) * ROLL::SPACE;
}

auto cleared(const SHEET::Measure &measure, Integer top, Float east)
  -> Integer {
  Integer high = SHEET::FLOOR;
  for (const SHEET::Chord &chord : measure.chords)
    for (const SHEET::Head &head : chord.heads) {
      if (::western(measure, chord, head, top) > east) continue;
      high = std::min(high, head.seat - (head.sign == NONE ? 0 : ::TALL));
    }
  return high;
}

void numbered(const INK::Hand &hand, Whole bar) {
  const Float x =
    bar == hand.row.first ? INK::west(hand) : hand.sheet.measures[bar].x;
  const Integer top = hand.sheet.staves.front().top;
  const String text = std::to_string(hand.sheet.bars[bar].number);
  const Float size = ::sized(hand.size);
  const Float wide =
    Float(text.size()) * ::ADVANCE * size + ::GAP * ROLL::SPACE;
  const Integer clear = ::cleared(hand.sheet.measures[bar], top, x + wide);
  const Float y =
    INK::down(hand.row, std::min(top, clear - ::OVER)) - ::NUMBER * size;
  hand.page.glyphs.push_back({text, x, y, size, INK::QUIET});
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::INK::numbers(const Hand &hand) {
  for (Whole bar = hand.row.first; bar < hand.row.last; ++bar)
    ::numbered(hand, bar);
}
