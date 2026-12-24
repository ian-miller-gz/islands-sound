// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../piano.heads.hpp"
#include "sheet.gamut.hpp"
#include "sheet.ink.cuts.hpp"
#include "sheet.ink.hpp"
#include "sheet.ratios.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace INK = SOUND::VIEWS::ROLL::SHEET::INK;
namespace RATIO = SOUND::VIEWS::ROLL::SHEET::RATIO;
namespace WEIGHTS = SOUND::VIEWS::ROLL::WEIGHTS;
using SHEET::Chord;
using SHEET::Head;

constexpr STRING::Hot SEMIBREVE = "\U0001D15D", DOT = "\U0001D16D";

constexpr INK::Cut PLAIN = {0.1985f, 0.134f}, BROAD = {0.257f, 0.134f};
constexpr INK::Cut CROSSED = {0.2005f, 0.134f}, POINT = {0.047f, 0.278f};

auto shaped(const Chord &chord, const Head &head, Flag drums) -> STRING::Hot {
  if (drums) return ROLL::headed(head.pitch);
  if (chord.piece.base >= SHEET::STEMLESS) return ::SEMIBREVE;
  return chord.piece.base > PULSES ? ROLL::HOLLOW : ROLL::PLAIN;
}

auto cut(std::string_view shape) -> const INK::Cut & {
  if (shape == ::SEMIBREVE) return ::BROAD;
  return shape == ROLL::PLAIN || shape == ROLL::HOLLOW ? ::PLAIN : ::CROSSED;
}

void dotted(
  const INK::Hand &hand, const Chord &chord, const Head &head, Float x) {
  const Flag lined = head.seat % 2 == 0;
  const Float y = INK::down(hand.row, lined ? head.seat - 1 : head.seat);
  for (Whole dot = 0; dot < chord.piece.dots; ++dot) {
    const Float along = RATIO::HEAD + RATIO::DOT + Float(dot) * RATIO::POINT;
    hand.page.glyphs.push_back(
      INK::set(
        ::DOT, ::POINT, x + along * ROLL::SPACE, y,
        head.echo ? INK::ECHO : INK::NOTE));
    hand.page.glyphs.back().owner = {head.row, head.row};
  }
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::INK::heads(const Hand &hand, Whole bar) {
  const Measure &measure = hand.sheet.measures[bar];
  const Flag drums = hand.sheet.source.drums;
  for (const Chord &chord : measure.chords)
    for (const Head &head : chord.heads) {
      const Float x = middle(measure, chord, head),
                  y = down(hand.row, head.seat);
      const Whole ink = head.echo ? ECHO : NOTE;
      const STRING::Hot shape = ::shaped(chord, head, drums);
      hand.page.glyphs.push_back(INK::set(shape, ::cut(shape), x, y, ink));
      hand.page.glyphs.back().row = head.row;
      ledgers(hand, chord.staff, head.seat, x, ink, {head.row, head.row});
      if (chord.piece.dots != 0) ::dotted(hand, chord, head, x);
      if (head.sign == NONE) continue;
      hand.page.glyphs.push_back(
        INK::set(
          STAFF::SIGN::GLYPHS[head.sign], SIGNS[head.sign],
          bent(measure, chord, head), y, ink));
      hand.page.glyphs.back().owner = {head.row, head.row};
    }
}
