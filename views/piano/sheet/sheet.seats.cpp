// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.ink.hpp"
#include "sheet.steps.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace ROLL = SOUND::VIEWS::ROLL;

void noted(
  SHEET::Sheet &sheet, const SHEET::Row &row, const SHEET::Measure &measure,
  const SHEET::Chord &chord) {
  const SHEET::Row own = SHEET::INK::own(row);
  for (const SHEET::Head &head : chord.heads) {
    if (head.held || head.row >= sheet.seats.size()) continue;
    const Float half = ROLL::HALF * ROLL::SPACE;
    sheet.seats[head.row] = {
      (SHEET::INK::middle(measure, chord, head) - half) * row.size,
      (SHEET::INK::down(own, head.seat) - half) * row.size, true};
  }
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::seated(Sheet &sheet) {
  const auto plated = [](const Sound &one) { return one.row != NONE; };
  sheet.seats.assign(
    Whole(std::ranges::count_if(sheet.source.sounds, plated)), Seat{});
  for (const Row &row : sheet.rows)
    for (Whole bar = row.first; bar < row.last; ++bar)
      for (const Chord &chord : sheet.measures[bar].chords)
        ::noted(sheet, row, sheet.measures[bar], chord);
}
