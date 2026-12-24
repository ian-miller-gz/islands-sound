// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.ink.hpp"
#include "sheet.rows.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace INK = SOUND::VIEWS::ROLL::SHEET::INK;
namespace FENCE = SOUND::VIEWS::ROLL::SHEET::FENCE;
namespace WEIGHTS = SOUND::VIEWS::ROLL::WEIGHTS;

constexpr Integer UPPER = 3, LOWER = 5;

struct Fence {
  Float top = 0.0f, deep = 0.0f;
};

auto fenced(const INK::Hand &hand) -> Fence {
  const Float top = INK::down(hand.row, hand.sheet.staves.front().top);
  const Integer foot = hand.sheet.staves.back().top + SHEET::SPAN;
  return {top, INK::down(hand.row, foot) - top};
}

void upright(const INK::Hand &hand, Float x, Float wide, Whole ink) {
  const Fence fence = ::fenced(hand);
  const Float breadth = INK::thin(wide, hand.size);
  hand.page.blocks.push_back({x, fence.top, breadth, fence.deep, ink});
}

void dotted(const INK::Hand &hand, Float x, Whole ink) {
  constexpr STRING::Hot ROUND = "\U0001D16D";
  constexpr INK::Cut POINT = {0.047f, 0.278f, 1.3f};
  for (const SHEET::Stave &stave : hand.sheet.staves)
    for (const Integer seat : {::UPPER, ::LOWER})
      hand.page.glyphs.push_back(
        INK::set(ROUND, POINT, x, INK::down(hand.row, stave.top + seat), ink));
}

void heavy(const INK::Hand &hand, Float x, Float way, Flag dots) {
  const Float edge = way > 0.0f ? x : x - FENCE::THICK * ROLL::SPACE;
  const Whole ink = dots && !hand.sheet.source.looping ? INK::QUIET : INK::NOTE;
  ::upright(hand, edge, FENCE::THICK, ink);
  const Float thin = x + way * (FENCE::THICK + FENCE::APART) * ROLL::SPACE;
  const Float bar = INK::thin(WEIGHTS::BAR, hand.size);
  ::upright(hand, thin - ROLL::HALF * bar, WEIGHTS::BAR, ink);
  if (dots) ::dotted(hand, thin + way * FENCE::DOTS * ROLL::SPACE, ink);
}

void closed(const INK::Hand &hand, Whole bar) {
  const Vector<SHEET::Bar> &bars = hand.sheet.bars;
  const SHEET::Measure &measure = hand.sheet.measures[bar];
  const Float x = measure.x + measure.wide;
  if (bars[bar].closes) return ::heavy(hand, x, -1.0f, true);
  if (SHEET::final(hand.sheet, bar)) return ::heavy(hand, x, -1.0f, false);
  const Flag inside = bar + 1 < hand.row.last;
  const Flag signs = inside && SHEET::changed(hand.sheet, bar + 1) > 0.0f;
  if (inside && bars[bar + 1].opens && !signs) return;
  const Float wide = INK::thin(WEIGHTS::BAR, hand.size);
  ::upright(
    hand, x - ROLL::HALF * wide, WEIGHTS::BAR,
    bars[bar].spare ? INK::SPARE : INK::NOTE);
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::INK::bars(const Hand &hand) {
  for (Whole bar = hand.row.first; bar < hand.row.last; ++bar) {
    ::closed(hand, bar);
    if (!hand.sheet.bars[bar].opens) continue;
    const Float signs = bar == hand.row.first ? 0.0f : cleared(hand.sheet, bar);
    ::heavy(hand, hand.sheet.measures[bar].x + signs, 1.0f, true);
  }
}
