// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.steps.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;

Whole made = 0;

void ordered(SHEET::Measure &measure) {
  std::ranges::stable_sort(measure.chords, {}, [](const SHEET::Chord &chord) {
    return std::make_tuple(chord.piece.at, chord.staff, chord.voice);
  });
}

void penned(SHEET::Sheet &sheet, Whole at) {
  const SHEET::Bar &bar = sheet.bars[at];
  SHEET::Measure &measure = sheet.measures[at];
  ::ordered(measure);
  if (!sheet.source.drums) SHEET::altered(measure, bar);
  SHEET::beamed(measure, bar);
  SHEET::stemmed(measure, sheet.staves, sheet.source.drums);
  SHEET::crowded(measure);
  SHEET::bent(measure, sheet.staves);
  SHEET::columned(measure, bar, sheet.source.drums);
  SHEET::settled(measure, sheet.staves);
}

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::engraved(Source source) -> Sheet {
  Sheet sheet;
  sheet.source = std::move(source);
  const Flag drums = sheet.source.drums;
  sheet.staves = staved(sheet.source);
  sheet.bars = barred(sheet.source);
  handed(sheet.bars, sheet.source, sheet.staves);
  const Take take = quantised(sheet.source, sheet.bars, sheet.staves);
  sheet.measures = filled(take, sheet.bars, sheet.staves.size(), drums);
  for (Whole bar = 0; bar < sheet.bars.size(); ++bar) ::penned(sheet, bar);
  rowed(sheet);
  for (Measure &measure : sheet.measures) tipped(measure, sheet.staves);
  stacked(sheet);
  seated(sheet);
  sheet.made = ++::made;
  return sheet;
}
