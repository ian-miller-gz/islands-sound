// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "sheet.bars.hpp"
#include "sheet.columns.hpp"
#include "sheet.ratios.hpp"

auto SOUND::VIEWS::ROLL::SHEET::moments(const Measure &measure, const Bar &bar)
  -> Vector<Column> {
  Vector<Whole> times = {0};
  for (const Chord &chord : measure.chords) times.push_back(chord.piece.at);
  for (const Turn &turn : bar.turns) times.push_back(turn.at);
  std::ranges::sort(times);
  times.erase(std::ranges::unique(times).begin(), times.end());
  Vector<Column> columns;
  for (const Whole at : times) columns.push_back({at});
  columns.front() = {0, bar.at, RATIO::HEAD, RATIO::HEAD};
  return columns;
}

void SOUND::VIEWS::ROLL::SHEET::turned(Measure &measure, const Bar &bar) {
  const Key *was = &bar.key;
  for (const Turn &turn : bar.turns) {
    const Float signs = lettered(*std::exchange(was, &turn.key), turn.key);
    if (signs == 0.0f) continue;
    Column &column =
      *std::ranges::lower_bound(measure.columns, turn.at, {}, &Column::at);
    column.left += signs + RATIO::HEAD;
    column.west += signs + RATIO::HEAD;
    column.turned = true;
  }
}
