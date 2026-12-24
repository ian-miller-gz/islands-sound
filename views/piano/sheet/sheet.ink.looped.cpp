// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "sheet.ink.hpp"

namespace {
constexpr Float HOOK = 0.7f;
}

void SOUND::VIEWS::ROLL::SHEET::INK::looped(
  const Hand &hand, const SOUND::Span &loop, Float y) {
  const Bar &first = hand.sheet.bars[hand.row.first];
  const Bar &last = hand.sheet.bars[hand.row.last - 1];
  const Whole ends = last.at + last.length;
  if (loop.to <= first.at || loop.from >= ends) return;
  const Float from = edged(hand.row, std::max(loop.from, first.at));
  const Float to = edged(hand.row, std::min(loop.to, ends));
  const Float thin = INK::thin(WEIGHTS::BAR, hand.size), hook = ::HOOK * SPACE;
  hand.page.blocks.push_back({from, y, to - from, thin});
  if (loop.from >= first.at) hand.page.blocks.push_back({from, y, thin, hook});
  if (loop.to <= ends) hand.page.blocks.push_back({to - thin, y, thin, hook});
}
