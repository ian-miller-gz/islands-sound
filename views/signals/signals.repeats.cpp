// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../views.ends.hpp"
#include "signals.plotted.hpp"

namespace {
using namespace SOUND;
namespace SIGNALS = SOUND::VIEWS::SIGNALS;

struct Loop {
  Whole opens = 0, closes = 0, from = 0, carried = 0;
};

auto landed(const SIGNALS::Point &point, const ::Loop &loop, Whole pass)
  -> Whole {
  const Whole moved = point.at - loop.opens + loop.from;
  return loop.opens + TIMELINE::opened(moved, loop.from, loop.carried) +
         pass * loop.carried;
}

auto landed(
  const Vector<SIGNALS::Point> &first, const ::Loop &loop, Whole pass,
  Vector<SIGNALS::Point> &found) -> Flag {
  const Whole close = std::min(
    loop.closes,
    loop.opens + (pass + 1) * loop.carried - loop.from % loop.carried);
  const Whole start = found.size();
  for (const SIGNALS::Point &point : first) {
    const Whole at = ::landed(point, loop, pass);
    if (at >= loop.closes) break;
    found.push_back(point);
    found.back().at = at;
  }
  for (Whole row = start; row < found.size(); ++row)
    found[row].until = row + 1 < found.size() ? found[row + 1].at : close;
  return found.size() > start;
}

void repeated(
  const ARRANGEMENT::TRACK::LANE::Clip &span, Vector<SIGNALS::Point> &found) {
  const Inventory &pool = INVENTORY::held();
  if (span.stock >= pool.stocks.size()) return;
  const ::Loop loop = {
    span.at, span.at + span.frames, span.from, VIEWS::ENDS::length(span.stock)};
  if (loop.carried == 0) return;
  const Vector<SIGNALS::Point> first = SIGNALS::passed(span);
  Whole pass = 1;
  while (::landed(first, loop, pass, found)) ++pass;
}

}  // namespace

auto SOUND::VIEWS::SIGNALS::repeats() -> Vector<Point> {
  Vector<Point> found;
  for (const ARRANGEMENT::TRACK::LANE::Clip &span :
       TIMELINE::spans(attended(), laned()))
    ::repeated(span, found);
  return found;
}
