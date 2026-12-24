// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.steps.hpp"
#include "sheet.ratios.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
using SHEET::Chord;
using SHEET::Head;

constexpr Integer SECOND = 1;

void flipped(Vector<Head> &heads, Flag down) {
  const Head *last = nullptr;
  for (Whole at = 0; at < heads.size(); ++at) {
    Head &head = heads[down ? at : heads.size() - 1 - at];
    head.flipped = last != nullptr && !last->flipped &&
                   std::abs(head.seat - last->seat) <= ::SECOND;
    last = &head;
  }
}

auto shared(const Chord &upper, const Chord &lower) -> Flag {
  const Flag filled = upper.piece.base <= PULSES && lower.piece.base <= PULSES;
  return upper.heads.back().seat == lower.heads.front().seat &&
         upper.heads.back().pitch == lower.heads.front().pitch && filled &&
         upper.piece.dots == lower.piece.dots;
}

void parted(const Chord &upper, Chord &lower) {
  const Integer gap = lower.heads.front().seat - upper.heads.back().seat;
  if (gap > ::SECOND || ::shared(upper, lower)) return;
  lower.aside = SHEET::RATIO::ASIDE;
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::crowded(Measure &measure) {
  std::map<std::pair<Whole, Whole>, const Chord *> uppers;
  for (Chord &chord : measure.chords) {
    if (chord.rest) continue;
    ::flipped(chord.heads, chord.down);
    const std::pair<Whole, Whole> spot = {chord.piece.at, chord.staff};
    if (chord.voice == 0)
      uppers[spot] = &chord;
    else if (uppers.contains(spot))
      ::parted(*uppers[spot], chord);
  }
}
