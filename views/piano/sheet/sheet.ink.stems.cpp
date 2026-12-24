// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.ink.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace INK = SOUND::VIEWS::ROLL::SHEET::INK;
namespace WEIGHTS = SOUND::VIEWS::ROLL::WEIGHTS;
using SHEET::Chord;

constexpr Float ATTACHED = 0.15f, HOOK = 1.1f, FALL = 2.1f, THICK = 0.2f;
constexpr Float RANK = WEIGHTS::BEAM + WEIGHTS::GAP;
constexpr STRING::Hot UP[] = {"", "\U0001D16E", "\U0001D16F", "\U0001D170"};
constexpr Float TOPPED[] = {0.0f, 1.0045f, 1.0045f, 1.1495f};
constexpr Whole MOST = 3;

void hooked(const INK::Hand &hand, const Chord &chord, Float x, Float y) {
  const Whole count = std::min(chord.flags, ::MOST), ink = INK::worn(chord);
  if (!chord.down) {
    hand.page.glyphs.push_back(
      {::UP[count], x - ROLL::HALF * INK::thin(WEIGHTS::STEM, hand.size),
       y + ::TOPPED[count] * ROLL::EM, ROLL::EM, ink, NONE, INK::owned(chord)});
    return;
  }
  for (Whole rank = 0; rank < count; ++rank)
    hand.page.lines.push_back(
      {x, y - Float(rank) * ::RANK * ROLL::SPACE, ::HOOK * ROLL::SPACE,
       -::FALL * ROLL::SPACE, ::THICK * ROLL::SPACE, ink, GUI::Shape::RISE,
       INK::owned(chord)});
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::INK::stems(const Hand &hand, Whole bar) {
  const Measure &measure = hand.sheet.measures[bar];
  const Float wide = thin(WEIGHTS::STEM, hand.size);
  for (const Chord &chord : measure.chords) {
    if (chord.rest || chord.piece.base >= STEMLESS) continue;
    const Head &far = chord.down ? chord.heads.front() : chord.heads.back();
    const Float lean = (chord.down ? ::ATTACHED : -::ATTACHED) * SPACE;
    const Float root = down(hand.row, far.seat) + lean;
    const Float tip = tipped(hand.row, chord), x = stemmed(measure, chord);
    hand.page.blocks.push_back(
      {x - HALF * wide, std::min(root, tip), wide, std::abs(tip - root),
       worn(chord), owned(chord)});
  }
}

void SOUND::VIEWS::ROLL::SHEET::INK::flags(const Hand &hand, Whole bar) {
  const Measure &measure = hand.sheet.measures[bar];
  for (const Chord &chord : measure.chords)
    if (!chord.rest && chord.flags != 0 && chord.group == NONE)
      ::hooked(hand, chord, stemmed(measure, chord), tipped(hand.row, chord));
}
