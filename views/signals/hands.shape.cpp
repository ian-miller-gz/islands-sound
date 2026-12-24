// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../inventory.hpp"
#include "signals.bend.hpp"

namespace {
using namespace SOUND;
using VIEWS::SIGNALS::Leaving;
using VIEWS::SIGNALS::Point;

constexpr STRING::Hot SHAPED = "shape";

auto among(const Vector<Whole> &rows, Whole row) -> Flag {
  return std::find(rows.begin(), rows.end(), row) != rows.end();
}

auto neighbours(Whole row) -> Flag {
  const Vector<Point> &drawn = VIEWS::SIGNALS::shown();
  return row + 1 < drawn.size() && drawn[row].stock == drawn[row + 1].stock &&
         drawn[row].until == drawn[row + 1].at;
}

void gathered(Vector<Leaving> &segments, Whole row) {
  const Vector<Point> &drawn = VIEWS::SIGNALS::shown();
  const Whole stock = drawn[row].stock;
  segments.push_back({stock, drawn[row].index});
  if (!::neighbours(row) || drawn[row + 1].index == NONE) return;
  const Whole opens = VIEWS::SIGNALS::row(stock, drawn[row].index).at;
  const Whole closes = VIEWS::SIGNALS::row(stock, drawn[row + 1].index).at;
  for (const Whole index : VIEWS::SIGNALS::between(stock, opens, closes))
    segments.push_back({stock, index});
}

auto settled(const Leaving &one, Whole shape) -> Flag {
  const VIEWS::SIGNALS::Row held = VIEWS::SIGNALS::row(one.stock, one.index);
  return held.shape == shape && held.bend == 0.0f;
}

void wrote(const Vector<Leaving> &segments, Whole stock, Whole shape) {
  HISTORY::take(stock, INVENTORY::held().stocks[stock]);
  for (const Leaving &one : segments) {
    if (one.stock != stock) continue;
    INVENTORY::shape(stock, one.index, shape);
    INVENTORY::bend(stock, one.index, 0.0f);
  }
  HISTORY::wrote(::SHAPED, stock, INVENTORY::held().stocks[stock]);
}

}  // namespace

auto SOUND::VIEWS::SIGNALS::joined(const Vector<Whole> &rows)
  -> Vector<Leaving> {
  Vector<Leaving> segments;
  for (const Whole row : rows) {
    if (row >= shown().size() || shown()[row].index == NONE) continue;
    const Flag onward = ::neighbours(row) && ::among(rows, row + 1);
    const Flag closing =
      row > 0 && ::neighbours(row - 1) && ::among(rows, row - 1);
    if (onward || !closing) ::gathered(segments, row);
  }
  return segments;
}

auto SOUND::VIEWS::SIGNALS::wearing(
  const Vector<Leaving> &segments, Whole shape) -> Whole {
  return Whole(
    std::count_if(
      segments.begin(), segments.end(), [shape](const Leaving &one) {
        return INVENTORY::shape(one.stock, one.index) == shape;
      }));
}

void SOUND::VIEWS::SIGNALS::reshape(
  const Vector<Leaving> &segments, Whole shape) {
  if (std::all_of(
        segments.begin(), segments.end(),
        [shape](const Leaving &one) { return ::settled(one, shape); }))
    return;
  Vector<Whole> stocks;
  HISTORY::begin();
  for (const Leaving &one : segments) {
    if (::among(stocks, one.stock)) continue;
    stocks.push_back(one.stock);
    ::wrote(segments, one.stock, shape);
  }
  HISTORY::end();
}
