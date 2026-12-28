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

void heavy(const INK::Hand &hand, Float x) {
  const Float edge = x - FENCE::THICK * ROLL::SPACE;
  ::upright(hand, edge, FENCE::THICK, INK::NOTE);
  const Float thin = edge - FENCE::APART * ROLL::SPACE;
  const Float bar = INK::thin(WEIGHTS::BAR, hand.size);
  ::upright(hand, thin - ROLL::HALF * bar, WEIGHTS::BAR, INK::NOTE);
}

void closed(const INK::Hand &hand, Whole bar) {
  const SHEET::Measure &measure = hand.sheet.measures[bar];
  const Float x = measure.x + measure.wide;
  if (SHEET::final(hand.sheet, bar)) return ::heavy(hand, x);
  const Float wide = INK::thin(WEIGHTS::BAR, hand.size);
  ::upright(
    hand, x - ROLL::HALF * wide, WEIGHTS::BAR,
    hand.sheet.bars[bar].spare ? INK::SPARE : INK::NOTE);
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::INK::bars(const Hand &hand) {
  for (Whole bar = hand.row.first; bar < hand.row.last; ++bar)
    ::closed(hand, bar);
}
