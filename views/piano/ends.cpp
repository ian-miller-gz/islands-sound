// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../inventory.hpp"
#include "../views.ends.hpp"
#include "piano.bench.hpp"
#include "piano.grid.hpp"
#include "piano.hands.hpp"
#include "piano.seams.hpp"
#include "piano.spans.hpp"
#include "piano.washes.hpp"

namespace {
using namespace SOUND;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;
using VIEWS::ENDS::Line;

constexpr Float FLAT = 0.0f;

VIEWS::Sided<VIEWS::ENDS::Pool> pool;
VIEWS::Sided<Whole> born;

auto pulled() -> Whole {
  return SYSTEMS::bounded(VIEWS::ROLL::HANDS::GET::stroke().to);
}

auto bed() -> VIEWS::ENDS::Bed {
  const Flag editing = VIEWS::ROLL::MODE::editing();
  return {
    VIEWS::ROLL::board(),
    VIEWS::ROLL::ROWS::deep(),
    VIEWS::ROLL::scaled(),
    VIEWS::ROLL::grain(),
    VIEWS::ROLL::bench().snap,
    VIEWS::ROLL::BEDDED,
    VIEWS::ENDS::HELD,
    editing ? VIEWS::ROLL::OVER : ::FLAT,
    !editing,
    VIEWS::ROLL::papered() ? ::pulled : nullptr};
}

auto line(const VIEWS::ROLL::Span &span, const Stock &stock) -> Line {
  const Whole run = span.closes - span.opens;
  const Whole floor = std::min(INVENTORY::carried(stock), run);
  const Whole length = std::min(INVENTORY::length(stock), run);
  const SYSTEMS::Piece piece =
    SYSTEMS::cut(span.opens + floor, span.closes).front();
  return {span.stock, floor,    length, piece.from, piece.to - piece.from,
          span.opens, piece.top};
}

auto rowed(const VIEWS::ROLL::Span &span, const Stock &stock) -> Line {
  Line one = ::line(span, stock);
  const Whole ends = span.opens + (one.length == 0 ? one.floor : one.length);
  const Whole last = ends > span.opens ? ends - 1 : ends;
  const SYSTEMS::System &row =
    SYSTEMS::GET::systems()[SYSTEMS::placed(last).system];
  const Vector<SYSTEMS::Piece> pieces =
    SYSTEMS::cut(row.first, std::min(row.last, span.closes));
  one.west = pieces.front().from;
  one.room = pieces.front().to - pieces.front().from;
  one.top = row.north;
  one.deep = row.deep;
  one.at = SYSTEMS::edged(SYSTEMS::placed(last).system, ends) - one.west;
  one.most = span.closes - span.opens;
  return one;
}

auto lined() -> Vector<Line> {
  const Inventory &pool = INVENTORY::held();
  const Flag paged = VIEWS::ROLL::papered();
  Vector<Line> lines;
  for (const VIEWS::ROLL::Span &span : VIEWS::ROLL::spans()) {
    if (span.stock >= pool.stocks.size() || span.closes <= span.opens) continue;
    const Stock &stock = pool.stocks[span.stock];
    lines.push_back(paged ? ::rowed(span, stock) : ::line(span, stock));
  }
  return lines;
}

}  // namespace

void SOUND::VIEWS::ROLL::ends() {
  const GUI::Handle page = document();
  if (VIEWS::reborn(::born())) ::pool() = {};
  if (papered() && !MODE::editing()) return SHED::ends();
  VIEWS::ENDS::lay(page, ::bed(), ::lined(), ::pool());
}

void SOUND::VIEWS::ROLL::SHED::ends() {
  const GUI::Handle page = document();
  if (VIEWS::reborn(::born())) ::pool() = {};
  VIEWS::ENDS::bare(page, {VIEWS::ROLL::board()}, ::pool());
}
