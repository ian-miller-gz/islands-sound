// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../inventory.hpp"
#include "../views.ends.hpp"
#include "piano.internal.hpp"
#include "piano.rows.hpp"

namespace {
using namespace SOUND;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

constexpr Whole LATER = 1;
constexpr Float HALF = 0.5f;

struct Laid {
  Vector<VIEWS::ENDS::Line> lines;
  Vector<Vector<SYSTEMS::Piece>> pieces;
};

VIEWS::Sided<VIEWS::ENDS::Pool> pool;
VIEWS::Sided<Whole> born;

auto bed() -> VIEWS::ENDS::Bed {
  return {VIEWS::ROLL::board(),      VIEWS::ROLL::ROWS::deep(),
          VIEWS::ROLL::scaled(),     VIEWS::ROLL::grain(),
          VIEWS::ROLL::bench().snap, VIEWS::ROLL::BEDDED};
}

auto repeated(Vector<SYSTEMS::Piece> pieces, Whole looped)
  -> Vector<SYSTEMS::Piece> {
  const SYSTEMS::Place at = SYSTEMS::placed(looped);
  for (Whole piece = ::LATER; piece < pieces.size(); ++piece) {
    SYSTEMS::Piece &one = pieces[piece];
    if (at.system > one.system) one.from = one.to;
    if (at.system == one.system) one.from = std::clamp(at.x, one.from, one.to);
  }
  return pieces;
}

void line(
  ::Laid &laid, const VIEWS::ROLL::Span &span, const Stock &stock, Float west) {
  const Whole run = span.closes - span.opens;
  const Whole floor = std::min(INVENTORY::carried(stock), run);
  const Whole length = std::min(INVENTORY::length(stock), run);
  Vector<SYSTEMS::Piece> pieces = ::repeated(
    SYSTEMS::cut(span.opens + floor, span.closes),
    length == 0 ? span.closes : span.opens + length);
  SYSTEMS::Piece &piece = pieces.front();
  laid.lines.push_back(
    {span.stock, floor, length, piece.from, piece.to - piece.from, span.opens,
     piece.top});
  piece.from -= west;
  laid.pieces.push_back(pieces);
}

auto lined(const VIEWS::ENDS::Bed &bed) -> ::Laid {
  const Inventory &pool = INVENTORY::held();
  const Float west = VIEWS::ENDS::headed(bed) * ::HALF;
  ::Laid laid;
  for (const VIEWS::ROLL::Span &span : VIEWS::ROLL::spans()) {
    if (span.stock >= pool.stocks.size() || span.closes <= span.opens) continue;
    ::line(laid, span, pool.stocks[span.stock], west);
  }
  return laid;
}

}  // namespace

void SOUND::VIEWS::ROLL::ends() {
  const GUI::Handle page = document();
  if (VIEWS::reborn(::born())) ::pool() = {};
  const VIEWS::ENDS::Bed bed = ::bed();
  const ::Laid laid = ::lined(bed);
  VIEWS::ENDS::lay(page, bed, laid.lines, ::pool());
  const SYSTEMS::Run run = {
    VIEWS::ENDS::MUTED, bed.deep, bed.under - VIEWS::ENDS::LAID};
  for (Whole row = 0; row < laid.pieces.size(); ++row)
    SYSTEMS::hung(page, VIEWS::ENDS::named(bed, row), laid.pieces[row], run);
}

void SOUND::VIEWS::ROLL::SHED::ends() {
  const GUI::Handle page = document();
  if (VIEWS::reborn(::born())) ::pool() = {};
  VIEWS::ENDS::bare(page, {VIEWS::ROLL::board()}, ::pool());
}
