// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.ink.hpp"
#include "sheet.ratios.hpp"

void SOUND::VIEWS::ROLL::SHEET::INK::ledgers(
  const Hand &hand, Whole staff, Integer seat, Float middle, Whole ink,
  Owner owner) {
  const Integer top = hand.sheet.staves[staff].top, foot = top + SPAN;
  const Float wide = (RATIO::HEAD + WEIGHTS::REACH) * 2.0f * SPACE;
  const Float deep = thin(WEIGHTS::LEDGER, hand.size);
  const auto lay = [&](Integer line) {
    hand.page.blocks.push_back(
      {middle - HALF * wide, down(hand.row, line) - HALF * deep, wide, deep,
       ink, owner});
  };
  for (Integer line = top - 2; line >= seat; line -= 2) lay(line);
  for (Integer line = foot + 2; line <= seat; line += 2) lay(line);
}
