// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.ink.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace INK = SOUND::VIEWS::ROLL::SHEET::INK;
namespace WEIGHTS = SOUND::VIEWS::ROLL::WEIGHTS;
using SHEET::Chord;

constexpr Float STUB = 1.1f, RANK = WEIGHTS::BEAM + WEIGHTS::GAP;
constexpr Whole HALVES = 2;

using Group = Vector<const Chord *>;

struct Span {
  Float from = 0.0f, to = 0.0f;
};

struct Rail {
  Float x = 0.0f, y = 0.0f, slope = 0.0f, way = 0.0f;
  auto at(Float place) const -> Float { return y + slope * (place - x); }
};

auto railed(
  const INK::Hand &hand, const SHEET::Measure &measure, const Group &group)
  -> Rail {
  const Chord &first = *group.front(), &last = *group.back();
  const Float west = INK::stemmed(measure, first);
  const Float east = INK::stemmed(measure, last);
  const Float y = INK::tipped(hand.row, first);
  const Float rise = INK::tipped(hand.row, last) - y;
  return {west, y, rise / (east - west), first.down ? -1.0f : 1.0f};
}

auto stubbed(const SHEET::Measure &measure, const Group &group, Whole at)
  -> Span {
  const Chord &chord = *group[at];
  const Float x = INK::stemmed(measure, chord), wide = ::STUB * ROLL::SPACE;
  const Whole pair = chord.piece.base * ::HALVES;
  const Flag east =
    at == 0 || (at + 1 < group.size() && chord.piece.at % pair == 0);
  return east ? Span{x, x + wide} : Span{x - wide, x};
}

auto ranked(const SHEET::Measure &measure, const Group &group, Whole rank)
  -> Vector<Span> {
  Vector<Span> spans;
  for (Whole at = 0; at < group.size();) {
    if (group[at]->flags <= rank) {
      ++at;
      continue;
    }
    Whole last = at;
    while (last + 1 < group.size() && group[last + 1]->flags > rank) ++last;
    spans.push_back(
      last == at ? ::stubbed(measure, group, at)
                 : Span{
                     INK::stemmed(measure, *group[at]),
                     INK::stemmed(measure, *group[last])});
    at = last + 1;
  }
  return spans;
}

void drawn(
  const INK::Hand &hand, const SHEET::Measure &measure, const Group &group) {
  const Rail rail = ::railed(hand, measure, group);
  const Whole ink = INK::worn(*group.front());
  const INK::Owner owner = {
    INK::owned(*group.front()).first, INK::owned(*group.back()).last};
  const Float stem = ROLL::HALF * INK::thin(WEIGHTS::STEM, hand.size);
  for (Whole rank = 0; rank < SHEET::RANKS; ++rank) {
    const Float under =
      rail.way * (Float(rank) * ::RANK + ROLL::HALF * WEIGHTS::BEAM);
    for (const Span &span : ::ranked(measure, group, rank)) {
      const Float from = span.from - stem, to = span.to + stem;
      const Float y = rail.at(from) + under * ROLL::SPACE;
      hand.page.lines.push_back(
        {from, y, to - from, rail.at(to) - rail.at(from),
         WEIGHTS::BEAM * ROLL::SPACE, ink, GUI::Shape::LINE, owner});
    }
  }
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::INK::beams(const Hand &hand, Whole bar) {
  const Measure &measure = hand.sheet.measures[bar];
  std::map<Whole, ::Group> groups;
  for (const Chord &chord : measure.chords)
    if (!chord.rest && chord.group != NONE)
      groups[chord.group].push_back(&chord);
  for (const auto &[group, chords] : groups) ::drawn(hand, measure, chords);
}
