// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.ink.hpp"
#include "sheet.ratios.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace INK = SOUND::VIEWS::ROLL::SHEET::INK;
namespace RATIO = SOUND::VIEWS::ROLL::SHEET::RATIO;

constexpr STRING::Hot CLEFS[] = {"\U0001D11E", "\U0001D122"};
constexpr Float STROKES[] = {0.85f, 1.65f}, HEAVY = 0.42f;
constexpr Integer HALFWAY = 4, INSIDE = 2;

void neutral(const INK::Hand &hand) {
  const Integer top = hand.sheet.staves.front().top + ::INSIDE;
  const Float from = INK::down(hand.row, top);
  const Float deep = INK::down(hand.row, top + ::HALFWAY) - from;
  for (const Float along : ::STROKES)
    hand.page.blocks.push_back(
      {INK::west(hand) + along * ROLL::SPACE, from,
       INK::thin(::HEAVY, hand.size), deep, INK::NOTE});
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::INK::clefs(const Hand &hand) {
  if (hand.sheet.source.drums) return ::neutral(hand);
  for (const SHEET::Stave &stave : hand.sheet.staves) {
    const Float x = INK::west(hand) + RATIO::SIGNED * ROLL::SPACE;
    hand.page.glyphs.push_back(
      {::CLEFS[stave.clef], x, INK::down(hand.row, stave.top + SHEET::SPAN),
       ROLL::EM, INK::NOTE});
  }
}
