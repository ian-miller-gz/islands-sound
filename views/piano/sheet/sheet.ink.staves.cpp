// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.ink.hpp"
#include "sheet.rows.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace INK = SOUND::VIEWS::ROLL::SHEET::INK;
namespace WEIGHTS = SOUND::VIEWS::ROLL::WEIGHTS;

constexpr Float BRACE = 0.6f, OFF = 0.25f, THICK = 0.24f;
constexpr Integer PAIR = 2;

void braced(const INK::Hand &hand, Float top, Float foot) {
  const Float edge = INK::west(hand) - ::OFF * ROLL::SPACE;
  const Float wide = ::BRACE * ROLL::SPACE, half = (foot - top) * ROLL::HALF;
  const Float weight = ::THICK * ROLL::SPACE;
  hand.page.lines.push_back(
    {edge - wide, top + half, wide, -half, weight, INK::NOTE,
     GUI::Shape::EASE});
  hand.page.lines.push_back(
    {edge - wide, top + half, wide, half, weight, INK::NOTE, GUI::Shape::EASE});
}

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::INK::west(const Hand &hand) -> Float {
  return SHEET::inset(hand.sheet, hand.size);
}

auto SOUND::VIEWS::ROLL::SHEET::INK::east(const Hand &hand) -> Float {
  const Measure &last = hand.sheet.measures[hand.row.last - 1];
  return last.x + last.wide + warned(hand.sheet, hand.row);
}

void SOUND::VIEWS::ROLL::SHEET::INK::staves(const Hand &hand) {
  const Float from = west(hand), wide = east(hand) - from;
  const Float deep = thin(WEIGHTS::LINE, hand.size);
  for (const Stave &stave : hand.sheet.staves)
    for (Integer line = 0; line <= SPAN; line += ::PAIR) {
      const Float y = down(hand.row, stave.top + line) - HALF * deep;
      hand.page.blocks.push_back({from, y, wide, deep, LINE});
    }
  if (hand.sheet.staves.size() < 2) return;
  const Float top = down(hand.row, hand.sheet.staves.front().top);
  const Float foot = down(hand.row, hand.sheet.staves.back().top + SPAN);
  const Float bar = thin(WEIGHTS::BAR, hand.size);
  hand.page.blocks.push_back({from, top, bar, foot - top, NOTE});
  ::braced(hand, top, foot);
}
