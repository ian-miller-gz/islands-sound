// SPDX-License-Identifier: AGPL-3.0-or-later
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

constexpr Float CLEAR = 0.35f, AWAY = 0.55f, BOW = 0.55f, THICK = 0.14f;
constexpr Float INTO = 1.0f, LONG = 6.0f, MORE = 0.35f;

auto risen(const Chord &chord, const Head &head) -> Flag {
  if (chord.paired) return chord.voice == 0;
  if (chord.heads.size() == 1) return chord.down;
  const Integer over = head.seat - chord.heads.front().seat;
  const Integer under = chord.heads.back().seat - head.seat;
  return over == under ? chord.down : over < under;
}

void bowed(
  const INK::Hand &hand, Float from, Float to, Float y, Flag up, Whole ink,
  INK::Owner owner) {
  const Float way = up ? -1.0f : 1.0f, half = (to - from) * ROLL::HALF;
  const Float bow =
    (half > ::LONG * ROLL::SPACE ? ::BOW + ::MORE : ::BOW) * ROLL::SPACE * way;
  const Float start = y + way * ::AWAY * ROLL::SPACE;
  const Float weight = ::THICK * ROLL::SPACE;
  hand.page.lines.push_back(
    {from, start, half, bow, weight, ink, GUI::Shape::FALL, owner});
  hand.page.lines.push_back(
    {from + half, start + bow, half, -bow, weight, ink, GUI::Shape::RISE,
     owner});
}

auto matched(
  const SHEET::Measure &measure, const Chord &from, Whole at, const Head &head)
  -> Float {
  for (const Chord &chord : measure.chords) {
    if (chord.staff != from.staff || chord.piece.at != at) continue;
    for (const Head &one : chord.heads)
      if (one.held && one.pitch == head.pitch)
        return INK::middle(measure, chord, one);
  }
  return -1.0f;
}

auto closed(
  const INK::Hand &hand, Whole bar, const Chord &chord, const Head &head)
  -> Float {
  const SHEET::Measure &measure = hand.sheet.measures[bar];
  const Whole close = chord.piece.at + chord.piece.run;
  const Float edge = measure.x + measure.wide;
  const Float clear = (RATIO::HEAD + ::CLEAR * ROLL::HALF) * ROLL::SPACE;
  if (close < hand.sheet.bars[bar].length) {
    const Float x = ::matched(measure, chord, close, head);
    return x < 0.0f ? edge : x - clear;
  }
  if (bar + 1 >= hand.row.last) return edge - ::CLEAR * ROLL::SPACE;
  const Float x = ::matched(hand.sheet.measures[bar + 1], chord, 0, head);
  return x < 0.0f ? edge : x - clear;
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::INK::ties(const Hand &hand, Whole bar) {
  const Measure &measure = hand.sheet.measures[bar];
  for (const Chord &chord : measure.chords)
    for (const Head &head : chord.heads) {
      const Float x = middle(measure, chord, head),
                  y = down(hand.row, head.seat);
      const Whole ink = head.echo ? ECHO : NOTE;
      const Float clear = (RATIO::HEAD + ::CLEAR * HALF) * SPACE;
      const Flag up = ::risen(chord, head);
      if (head.tied)
        ::bowed(
          hand, x + clear, ::closed(hand, bar, chord, head), y, up, ink,
          {head.row, head.row});
      if (head.held && bar == hand.row.first && chord.piece.at == 0)
        ::bowed(
          hand, x - clear - ::INTO * SPACE, x - clear, y, up, ink,
          {head.row, head.row});
    }
}
