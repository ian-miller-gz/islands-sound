// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.along.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;

auto held(const SHEET::Row &row, Whole pulse) -> Whole {
  const Whole bar = SHEET::barring(pulse);
  return std::clamp(bar, row.first, row.last - 1);
}

auto drawn(const SHEET::Sheet &sheet, const SHEET::Row &row, Float x) -> Whole {
  Whole bar = row.first;
  while (bar + 1 < row.last && sheet.measures[bar + 1].x <= x) ++bar;
  return bar;
}

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::barring(Whole pulse) -> Whole {
  const Vector<Bar> &bars = GET::sheet().bars;
  const auto next = std::ranges::upper_bound(bars, pulse, {}, &Bar::at);
  return next == bars.begin() ? 0 : Whole(next - bars.begin()) - 1;
}

auto SOUND::VIEWS::ROLL::SHEET::along(const Row &row, Whole pulse) -> Float {
  const Sheet &sheet = GET::sheet();
  const Whole bar = ::held(row, pulse);
  return stretched(sheet, bar, following(sheet, row, bar), pulse) * row.size;
}

auto SOUND::VIEWS::ROLL::SHEET::timed(const Row &row, Float x) -> Whole {
  const Sheet &sheet = GET::sheet();
  const Float own = x / row.size;
  const Whole bar = ::drawn(sheet, row, own);
  return read(sheet, bar, following(sheet, row, bar), own);
}

auto SOUND::VIEWS::ROLL::SHEET::edged(const Row &row, Whole pulse) -> Float {
  const Sheet &sheet = GET::sheet();
  const Whole bar = ::held(row, pulse);
  if (pulse <= sheet.bars[bar].at) return sheet.measures[bar].x * row.size;
  return stretched(sheet, bar, closed(sheet, bar), pulse) * row.size;
}

auto SOUND::VIEWS::ROLL::SHEET::bounded(const Row &row, Float x) -> Whole {
  const Sheet &sheet = GET::sheet();
  const Float own = x / row.size;
  const Whole bar = ::drawn(sheet, row, own);
  return read(sheet, bar, closed(sheet, bar), own);
}
