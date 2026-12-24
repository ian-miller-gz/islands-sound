// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.along.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
using SHEET::Column;
using SHEET::Post;

constexpr Float HALF = 0.5f;

auto between(const Post &west, const Post &east, Whole at) -> Float {
  if (east.at <= west.at) return west.x;
  const Float share = Float(at - west.at) / Float(east.at - west.at);
  return west.x + share * (east.x - west.x);
}

auto posted(const Vector<Column> &columns, Whole at, const Post &close)
  -> Post {
  if (at >= columns.size()) return close;
  return {columns[at].raw, columns[at].x};
}

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::closed(const Sheet &sheet, Whole bar) -> Post {
  const Bar &one = sheet.bars[bar];
  const Measure &measure = sheet.measures[bar];
  return {one.at + one.length, measure.x + measure.wide};
}

auto SOUND::VIEWS::ROLL::SHEET::following(
  const Sheet &sheet, const Row &row, Whole bar) -> Post {
  Post point = closed(sheet, bar);
  if (bar + 1 < row.last) point.x = sheet.measures[bar + 1].columns.front().x;
  return point;
}

auto SOUND::VIEWS::ROLL::SHEET::stretched(
  const Sheet &sheet, Whole bar, const Post &close, Whole pulse) -> Float {
  if (pulse >= close.at) return close.x;
  const Vector<Column> &columns = sheet.measures[bar].columns;
  const auto next = std::ranges::upper_bound(columns, pulse, {}, &Column::raw);
  const Whole at =
    next == columns.begin() ? 0 : Whole(next - columns.begin()) - 1;
  const Post west = ::posted(columns, at, close);
  return ::between(
    west, ::posted(columns, at + 1, close), std::max(pulse, west.at));
}

auto SOUND::VIEWS::ROLL::SHEET::read(
  const Sheet &sheet, Whole bar, const Post &close, Float x) -> Whole {
  const Vector<Column> &columns = sheet.measures[bar].columns;
  const Whole last = close.at - 1;
  Post west = ::posted(columns, 0, close);
  if (x <= west.x) return west.at;
  for (Whole at = 1; at <= columns.size(); ++at) {
    const Post east = ::posted(columns, at, close);
    if (x < east.x && east.x > west.x) {
      const Float share = (x - west.x) / (east.x - west.x);
      return std::min(
        last, west.at + Whole(share * Float(east.at - west.at) + ::HALF));
    }
    west = east;
  }
  return last;
}
