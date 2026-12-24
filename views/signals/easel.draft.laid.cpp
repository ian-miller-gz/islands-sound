// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "easel.draft.hpp"
#include "signals.panel.hpp"
#include "signals.runs.hpp"

namespace {
using namespace SOUND;
namespace SIGNALS = SOUND::VIEWS::SIGNALS;
using SIGNALS::Point;

auto closed(const Point &point) -> Whole {
  for (const SIGNALS::Span &span : SIGNALS::spans())
    if (
      span.stock == point.stock && span.opens <= point.at &&
      point.at < span.closes)
      return span.closes;
  return point.at;
}

void joined(Point &point, const Vector<Point> &standing) {
  const Whole closes = ::closed(point);
  point.until = closes;
  if (SIGNALS::DRAFT::spans()) point.shape = SHAPE::HOLD;
  for (const Point &row : standing) {
    if (row.stock != point.stock || row.at >= closes) continue;
    if (row.at > point.at) point.until = std::min(point.until, row.at);
    if (row.at > point.at || row.until <= point.at) continue;
    if (row.at != point.at && row.until >= closes) continue;
    point.shape = row.shape;
    point.bend = row.bend;
  }
}

}  // namespace

auto SOUND::VIEWS::SIGNALS::DRAFT::laid() -> Vector<Point> {
  Vector<Point> drawn;
  for (const Node &node : nodes()) {
    drawn.push_back(node.point);
    drawn.back().value = figured(node.point.value);
    drawn.back().shape = continuous() ? EASEL::shape() : Whole(SHAPE::HOLD);
  }
  if (drawn.empty()) return drawn;
  const Vector<Point> standing = SIGNALS::points();
  for (Whole row = 0; row < drawn.size(); ++row) {
    const Flag ends =
      row + 1 == drawn.size() || drawn[row + 1].at >= ::closed(drawn[row]);
    if (ends)
      ::joined(drawn[row], standing);
    else
      drawn[row].until = drawn[row + 1].at;
  }
  return drawn;
}
