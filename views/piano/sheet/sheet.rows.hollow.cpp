// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "sheet.rows.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;

constexpr Float BARE = 0.5f;

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::hollow(const Sheet &sheet, Whole bar) -> Flag {
  const Measure &one = sheet.measures[bar];
  return one.columns.size() == 1 &&
         std::ranges::all_of(one.chords, &Chord::full);
}

auto SOUND::VIEWS::ROLL::SHEET::narrowed(
  const Sheet &sheet, Whole bar, const Ends &tight, Float pull) -> Ends {
  const Float wide = tight.before + tight.after;
  const Float bare = ::BARE + reached(sheet, bar);
  const Float narrow = sheet.bars[bar].opens ? wide : std::min(bare, wide);
  const Float share = (narrow + (wide - narrow) * (pull - SHUT)) / wide;
  return {tight.before * share, tight.after * share};
}
