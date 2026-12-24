// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.ink.hpp"

#include "sheet.ratios.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace INK = SOUND::VIEWS::ROLL::SHEET::INK;
namespace RATIO = SOUND::VIEWS::ROLL::SHEET::RATIO;

constexpr Float SIDES[] = {1.0f, -1.0f};

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::INK::down(const Row &row, Integer seat)
  -> Float {
  return row.top + (Float(seat - CEILING) + HALF) * STEP;
}

auto SOUND::VIEWS::ROLL::SHEET::INK::tipped(const Row &row, const Chord &chord)
  -> Float {
  return row.top + (chord.tip - Float(CEILING) + HALF) * STEP;
}

auto SOUND::VIEWS::ROLL::SHEET::INK::middle(
  const Measure &measure, const Chord &chord) -> Float {
  return measure.columns[chord.column].x + (HALF + chord.aside) * SPACE;
}

auto SOUND::VIEWS::ROLL::SHEET::INK::middle(
  const Measure &measure, const Chord &chord, const Head &head) -> Float {
  const Float aside = head.flipped ? ::SIDES[chord.down] * RATIO::FLIP : 0.0f;
  return middle(measure, chord) + aside * SPACE;
}

auto SOUND::VIEWS::ROLL::SHEET::INK::bent(
  const Measure &measure, const Chord &chord, const Head &head) -> Float {
  return measure.columns[chord.column].x + (HALF - head.bend) * SPACE;
}

auto SOUND::VIEWS::ROLL::SHEET::INK::stemmed(
  const Measure &measure, const Chord &chord) -> Float {
  return middle(measure, chord) + ::SIDES[chord.down] * RATIO::STEM * SPACE;
}
