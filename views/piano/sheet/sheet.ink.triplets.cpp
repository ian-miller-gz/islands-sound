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

constexpr Float AWAY = 1.0f, HOOK = 0.6f, LETTER = 1.05f, ROOM = 0.55f;
constexpr Float ADVANCE = 0.5172f, TALL = 0.6263f;
constexpr STRING::Hot THREE = "3";

using Group = Vector<const Chord *>;

auto beamed(const Group &group) -> Flag {
  const Whole beam = group.front()->group;
  if (beam == NONE) return false;
  return std::ranges::all_of(
    group, [&](const Chord *one) { return one->group == beam; });
}

auto side(const Group &group) -> Float {
  for (const Chord *one : group)
    if (!one->rest) return one->down ? 1.0f : -1.0f;
  return -1.0f;
}

auto edge(const INK::Hand &hand, const Group &group, Float way) -> Float {
  const Integer top = hand.sheet.staves[group.front()->staff].top;
  Float y = INK::down(hand.row, way < 0.0f ? top : top + SHEET::SPAN);
  for (const Chord *one : group)
    if (!one->rest)
      y = way * std::max(way * y, way * INK::tipped(hand.row, *one));
  return y;
}

void bracketed(
  const INK::Hand &hand, Float from, Float to, Float y, Float way) {
  const Float thin = INK::thin(WEIGHTS::STEM, hand.size);
  const Float hook = ::HOOK * ROLL::SPACE, gap = ::ROOM * ROLL::SPACE;
  const Float middle = (from + to) * ROLL::HALF;
  const Float north = way < 0.0f ? y : y - hook;
  hand.page.blocks.push_back({from, y, middle - gap - from, thin});
  hand.page.blocks.push_back({middle + gap, y, to - middle - gap, thin});
  for (const Float x : {from, to})
    hand.page.blocks.push_back({x, north, thin, hook});
}

void figured(
  const INK::Hand &hand, const SHEET::Measure &measure, const Group &group) {
  const Float way = ::side(group), reach = RATIO::HEAD * ROLL::SPACE;
  const Float from = INK::middle(measure, *group.front()) - reach;
  const Float to = INK::middle(measure, *group.back()) + reach;
  const Float y = ::edge(hand, group, way) + way * ::AWAY * ROLL::SPACE;
  const Float size = ::LETTER * ROLL::SPACE;
  hand.page.glyphs.push_back(
    {::THREE, (from + to - ::ADVANCE * size) * ROLL::HALF,
     y + ROLL::HALF * ::TALL * size, size, INK::NOTE});
  if (!::beamed(group)) ::bracketed(hand, from, to, y, way);
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::INK::triplets(const Hand &hand, Whole bar) {
  const Measure &measure = hand.sheet.measures[bar];
  std::map<std::tuple<Whole, Whole, Whole>, ::Group> groups;
  for (const Chord &chord : measure.chords)
    if (chord.piece.three)
      groups[{chord.staff, chord.voice, chord.piece.cell}].push_back(&chord);
  for (const auto &[key, group] : groups) ::figured(hand, measure, group);
}
