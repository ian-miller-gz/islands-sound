// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.rows.hpp"

#include "../piano.across.hpp"
#include "sheet.gamut.hpp"
#include "sheet.ratios.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace RATIO = SOUND::VIEWS::ROLL::SHEET::RATIO;

constexpr Float FULL = 1.0f;

auto density(const SHEET::Sheet &sheet) -> Float {
  return sheet.source.density / ROLL::DENSITY::RESTING;
}

auto roomy(const SHEET::Sheet &sheet, const SHEET::Row &row) -> Flag {
  const Float room = SHEET::roomed(sheet, row.first, ::FULL);
  const Float taken = SHEET::total(sheet, row, SHEET::TIGHT);
  return taken + SHEET::warned(sheet, row) <= room;
}

auto blank(const SHEET::Sheet &sheet, Whole first) -> Whole {
  SHEET::Row row = {first, std::min(first + SHEET::SPARES, sheet.bars.size())};
  while (row.last > first + 1 && !::roomy(sheet, row)) --row.last;
  return row.last;
}

auto filled(const SHEET::Sheet &sheet, Whole first) -> Whole {
  const Vector<SHEET::Bar> &bars = sheet.bars;
  if (bars[first].spare) return ::blank(sheet, first);
  const Float room = SHEET::roomed(sheet, first, ::FULL);
  const Float pull = ::density(sheet);
  Float wide = SHEET::spread(sheet, first, false, pull);
  Whole last = first + 1;
  for (; last < bars.size() && !bars[last].spare; ++last) {
    wide += SHEET::spread(sheet, last, true, pull);
    if (wide > room) break;
  }
  while (last > first + 1 && !::roomy(sheet, {first, last})) --last;
  return last;
}

auto closing(const SHEET::Sheet &sheet, Whole last) -> Flag {
  return last == sheet.bars.size() || sheet.bars[last].spare;
}

void spaced(SHEET::Sheet &sheet, SHEET::Row &row) {
  auto [size, pull] = SHEET::fitted(sheet, row);
  if (!sheet.bars[row.first].spare && ::closing(sheet, row.last))
    pull = std::min(pull, ::density(sheet) * RATIO::SHORT);
  row.size = size;
  row.head = SHEET::headed(sheet, row.first, size);
  Float x = row.head;
  for (Whole bar = row.first; bar < row.last; ++bar)
    x = SHEET::seated(sheet, bar, bar != row.first, pull, x);
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::rowed(Sheet &sheet) {
  sheet.rows.clear();
  for (Whole first = 0; first < sheet.bars.size();) {
    Row row = {first, ::filled(sheet, first)};
    ::spaced(sheet, row);
    first = row.last;
    sheet.rows.push_back(row);
  }
}
