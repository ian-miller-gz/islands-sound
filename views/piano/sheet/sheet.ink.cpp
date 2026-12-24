// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.ink.hpp"

auto SOUND::VIEWS::ROLL::SHEET::INK::thin(Float spaces, Float size) -> Float {
  return WEIGHTS::drawn(WEIGHTS::Across{spaces * size}) / size;
}

auto SOUND::VIEWS::ROLL::SHEET::INK::set(
  STRING::Hot text, const Cut &cut, Float x, Float y, Whole ink) -> Glyph {
  const Float size = cut.size * EM;
  return {text, x - cut.across * size, y + cut.over * size, size, ink};
}

auto SOUND::VIEWS::ROLL::SHEET::INK::worn(const Chord &chord) -> Whole {
  const auto echoed = [](const Head &head) { return head.echo; };
  const Flag echo =
    !chord.heads.empty() && std::ranges::all_of(chord.heads, echoed);
  return echo ? ECHO : NOTE;
}

auto SOUND::VIEWS::ROLL::SHEET::INK::owned(const Chord &chord) -> Owner {
  if (chord.heads.empty()) return {};
  return {chord.heads.front().row, chord.heads.back().row};
}

auto SOUND::VIEWS::ROLL::SHEET::INK::drawn(const Sheet &sheet, Whole row)
  -> Page {
  Page page;
  const Row own = INK::own(sheet.rows[row]);
  const Hand hand = {sheet, own, page, sheet.rows[row].size};
  staves(hand);
  for (Whole bar = hand.row.first; bar < hand.row.last; ++bar) {
    heads(hand, bar);
    if (sheet.source.drums) strokes(hand, bar);
    rests(hand, bar);
    stems(hand, bar);
    beams(hand, bar);
    flags(hand, bar);
    ties(hand, bar);
    triplets(hand, bar);
  }
  bars(hand);
  numbers(hand);
  signs(hand);
  marks(hand);
  sized(page, hand.size);
  return page;
}
