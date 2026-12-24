// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../piano.across.hpp"
#include "sheet.ratios.hpp"
#include "sheet.rows.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace RATIO = SOUND::VIEWS::ROLL::SHEET::RATIO;

constexpr Whole TURNS = 24, JOINED = 2;
constexpr Float MOST = 64.0f, NOTHING = 0.0f, FULL = 1.0f, PAIR = 2.0f;

auto pulled(
  const SHEET::Sheet &sheet, const SHEET::Row &row, Float room, Float low,
  Float high) -> Float {
  for (Whole turn = 0; turn < ::TURNS; ++turn) {
    const Float middle = (low + high) * ROLL::HALF;
    (SHEET::total(sheet, row, middle) < room ? low : high) = middle;
  }
  return low;
}

auto vacant(const SHEET::Sheet &sheet, const SHEET::Row &row, Float size)
  -> Float {
  return SHEET::roomed(sheet, row.first, size) - SHEET::warned(sheet, row);
}

auto lowest(const SHEET::Sheet &sheet, const SHEET::Row &row) -> Float {
  const Flag alone = row.last == row.first + 1;
  return alone && SHEET::hollow(sheet, row.first) ? SHEET::SHUT : SHEET::TIGHT;
}

auto shrunk(const SHEET::Sheet &sheet, Float room, Float tight) -> Float {
  const Float edge = sheet.source.edge;
  const Float wide = sheet.source.wide - ::PAIR * edge;
  const Float ink = wide - room + tight - (SHEET::inset(sheet, ::FULL) - edge);
  return std::min(wide / ink, (wide + edge) / (ink + SHEET::braced(sheet)));
}

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::total(
  const Sheet &sheet, const Row &row, Float pull) -> Float {
  Float wide = 0.0f;
  for (Whole bar = row.first; bar < row.last; ++bar)
    wide += spread(sheet, bar, bar != row.first, pull);
  return wide;
}

auto SOUND::VIEWS::ROLL::SHEET::braced(const Sheet &sheet) -> Float {
  return sheet.staves.size() < ::JOINED ? 0.0f : RATIO::BRACED * SPACES;
}

auto SOUND::VIEWS::ROLL::SHEET::inset(const Sheet &sheet, Float size) -> Float {
  return std::max(sheet.source.edge / size, braced(sheet));
}

auto SOUND::VIEWS::ROLL::SHEET::roomed(
  const Sheet &sheet, Whole first, Float size) -> Float {
  const Source &page = sheet.source;
  return page.wide / size - headed(sheet, first, size) - page.edge / size;
}

auto SOUND::VIEWS::ROLL::SHEET::fitted(const Sheet &sheet, const Row &row)
  -> Fit {
  const Float room = ::vacant(sheet, row, ::FULL);
  const Float low = ::lowest(sheet, row), tight = total(sheet, row, low);
  if (tight <= room) {
    const Flag loose = total(sheet, row, ::NOTHING) <= room;
    const Float from = loose ? ::NOTHING : low, to = loose ? ::MOST : ::NOTHING;
    return {::FULL, ::pulled(sheet, row, room, from, to)};
  }
  const Float size = ::shrunk(sheet, room, tight);
  const Float least = sheet.source.least;
  if (size >= least) return {size, low};
  return {
    least, ::pulled(sheet, row, ::vacant(sheet, row, least), SHUT, TIGHT)};
}
