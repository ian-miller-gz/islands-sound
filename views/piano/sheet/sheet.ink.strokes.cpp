// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "../piano.heads.hpp"
#include "sheet.ink.cuts.hpp"
#include "sheet.ink.hpp"
#include "sheet.ratios.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace INK = SOUND::VIEWS::ROLL::SHEET::INK;
namespace RATIO = SOUND::VIEWS::ROLL::SHEET::RATIO;

constexpr STRING::Hot ACCENT = "\U0001D17B", GHOST = "\U0001D156";
constexpr std::string_view OPEN = "o";
constexpr STRING::Hot RING = "\u25CB";
constexpr INK::Cut STRESS = {0.258f, -0.146f}, ROUND = {0.3065f, 0.1425f};

auto opened(const SHEET::Chord &chord) -> Flag {
  return std::ranges::any_of(chord.heads, [](const SHEET::Head &head) {
    return ROLL::marked(head.pitch) == ::OPEN;
  });
}

auto loud(const SHEET::Chord &chord) -> Flag {
  return std::ranges::any_of(chord.heads, [](const SHEET::Head &head) {
    return head.loud == ROLL::HEADS::LOUD;
  });
}

void crowned(const INK::Hand &hand, const SHEET::Chord &chord, Float x) {
  const Float way = chord.down ? 1.0f : -1.0f;
  const Whole ink = INK::worn(chord);
  Float y = INK::tipped(hand.row, chord);
  if (::opened(chord)) {
    y += way * RATIO::RING * ROLL::SPACE;
    hand.page.glyphs.push_back(INK::set(::RING, INK::RING, x, y, ink));
    hand.page.glyphs.back().owner = INK::owned(chord);
  }
  if (!::loud(chord)) return;
  y += way * RATIO::STRESS * ROLL::SPACE;
  hand.page.glyphs.push_back(INK::set(::ACCENT, ::STRESS, x, y, ink));
  hand.page.glyphs.back().owner = INK::owned(chord);
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::INK::strokes(const Hand &hand, Whole bar) {
  const Measure &measure = hand.sheet.measures[bar];
  for (const Chord &chord : measure.chords) {
    if (chord.rest) continue;
    ::crowned(hand, chord, middle(measure, chord));
    for (const Head &head : chord.heads) {
      const std::string_view shape = ROLL::headed(head.pitch);
      if (head.loud != HEADS::SOFT || shape != ROLL::PLAIN) continue;
      hand.page.glyphs.push_back(set(
        ::GHOST, ::ROUND, middle(measure, chord, head),
        down(hand.row, head.seat), worn(chord)));
      hand.page.glyphs.back().owner = {head.row, head.row};
    }
  }
}
