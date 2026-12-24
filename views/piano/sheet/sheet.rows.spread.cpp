// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../piano.across.hpp"
#include "sheet.gamut.hpp"
#include "sheet.ratios.hpp"
#include "sheet.rows.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace RATIO = SOUND::VIEWS::ROLL::SHEET::RATIO;

constexpr Float SLACK = 0.0f;

auto squeezed(Float loose, Float ink, Float pull) -> Float {
  const Float tight = ink + RATIO::CLOSE;
  if (pull < SHEET::TIGHT) return tight * (pull - SHEET::SHUT);
  return tight + std::max(loose - tight, 0.0f) * (pull - SHEET::TIGHT);
}

auto lead(const SHEET::Sheet &sheet, Whole bar, Flag inside) -> Float {
  const Float left = sheet.measures[bar].columns.front().left;
  const Float opens = sheet.bars[bar].opens ? RATIO::OPENING : 0.0f;
  return RATIO::LEAD - RATIO::HEAD + left + opens +
         (inside ? SHEET::cleared(sheet, bar) / SHEET::SPACES : 0.0f);
}

auto gap(const SHEET::Sheet &sheet, Whole bar, Whole at, Float pull) -> Float {
  const Vector<SHEET::Column> &columns = sheet.measures[bar].columns;
  const Flag last = at + 1 == columns.size();
  const Whole to = last ? sheet.bars[bar].length : columns[at + 1].at;
  const Float close = sheet.bars[bar].closes ? RATIO::REPEAT : RATIO::TAIL;
  const Float east = last ? close : columns[at + 1].left;
  const Float rest = columns.size() == 1 ? RATIO::EMPTY : 0.0f;
  const Float spring = std::max(rest, SHEET::sprung(to - columns[at].at));
  const Float least = columns[at].right + east + RATIO::PAD;
  const Float line = std::max(close, SHEET::reached(sheet, bar));
  const Float next = last ? line : columns[at + 1].west;
  if (pull < ::SLACK) return ::squeezed(least, columns[at].east + next, pull);
  return std::max(least, spring * pull);
}

auto ends(const SHEET::Sheet &sheet, Whole bar, Flag inside, Float pull)
  -> SHEET::Ends {
  const SHEET::Ends tight = {
    ::lead(sheet, bar, inside), ::gap(sheet, bar, 0, SHEET::TIGHT)};
  return SHEET::narrowed(sheet, bar, tight, pull);
}

auto pressed(const SHEET::Sheet &sheet, Whole bar, Float pull) -> Flag {
  return pull < SHEET::TIGHT && SHEET::hollow(sheet, bar);
}

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::spread(
  const Sheet &sheet, Whole bar, Flag inside, Float pull) -> Float {
  if (::pressed(sheet, bar, pull)) {
    const Ends both = ::ends(sheet, bar, inside, pull);
    return (both.before + both.after) * SPACES;
  }
  Float wide = ::lead(sheet, bar, inside);
  for (Whole at = 0; at < sheet.measures[bar].columns.size(); ++at)
    wide += ::gap(sheet, bar, at, pull);
  return wide * SPACES;
}

auto SOUND::VIEWS::ROLL::SHEET::seated(
  Sheet &sheet, Whole bar, Flag inside, Float pull, Float x) -> Float {
  Measure &measure = sheet.measures[bar];
  measure.x = x;
  measure.narrow = ::pressed(sheet, bar, pull);
  if (measure.narrow) {
    const Float half = ROLL::HALF * SPACES;
    const Ends both = ::ends(sheet, bar, inside, pull);
    measure.columns.front().x = x + std::max(both.before * SPACES - half, 0.0f);
    measure.wide = (both.before + both.after) * SPACES;
    return x + measure.wide;
  }
  Float at = x + (::lead(sheet, bar, inside) - ROLL::HALF) * SPACES;
  for (Whole column = 0; column < measure.columns.size(); ++column) {
    measure.columns[column].x = at;
    at += ::gap(sheet, bar, column, pull) * SPACES;
  }
  measure.wide = at + ROLL::HALF * SPACES - x;
  return x + measure.wide;
}
