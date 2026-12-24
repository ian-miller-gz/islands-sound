// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>

#include "../../history.hpp"
#include "../../inventory.hpp"
#include "../../score.hpp"
#include "../../text.hpp"
#include "piano.acts.hpp"
#include "piano.hands.hpp"
#include "piano.internal.hpp"
#include "piano.ledger.hpp"
#include "piano.loose.hpp"
#include "piano.notice.hpp"
#include "piano.touch.hpp"

namespace {
using namespace SOUND;
namespace HANDS = SOUND::VIEWS::ROLL::HANDS;

constexpr STRING::Hot PULLED = "stretch";
constexpr STRING::Hot STOPPED = "piano.notice.stopped",
                      MET = "piano.notice.met";

struct Reach {
  Whole index = NONE, length = 0;
};

struct Stretch {
  Whole stock = NONE;
  Vector<::Reach> reaches;
};

auto reaching(Vector<::Stretch> &stocks, Whole stock) -> Vector<::Reach> & {
  for (::Stretch &held : stocks)
    if (held.stock == stock) return held.reaches;
  stocks.push_back({stock, {}});
  return stocks.back().reaches;
}

auto least(Whole length) -> Integer {
  const Whole step = std::max(HANDS::snapping(), VIEWS::ROLL::GRAIN);
  return Integer(std::min(length, step));
}

auto grew(const VIEWS::ROLL::Pip &pip, Integer by) -> Whole {
  const Integer wanted = Integer(pip.length) + by;
  return HANDS::bounded(pip, Whole(std::max(wanted, ::least(pip.length))));
}

void sharing(
  GUI::Handle page, Vector<::Stretch> &stocks, Whole pulled, Integer growth) {
  const Vector<VIEWS::ROLL::Pip> &drawn = VIEWS::ROLL::plates();
  for (const Whole row : VIEWS::ROLL::chosen(page)) {
    if (row == pulled || row >= drawn.size()) continue;
    const VIEWS::ROLL::Pip &pip = drawn[row];
    if (pip.index == NONE || pip.stock >= INVENTORY::held().stocks.size())
      continue;
    ::reaching(stocks, pip.stock).push_back({pip.index, ::grew(pip, growth)});
  }
}

void wrote(const Vector<::Stretch> &stocks) {
  for (const ::Stretch &stock : stocks) {
    Score score = INVENTORY::held().stocks[stock.stock].score;
    Flag moved = false;
    for (const ::Reach &reach : stock.reaches) {
      if (SCORE::stretch(score, reach.index, reach.length)) moved = true;
      if (score.notes[reach.index].length < reach.length)
        VIEWS::ROLL::said(TEXT::get(::MET));
    }
    if (!moved) continue;
    VIEWS::ROLL::took(stock.stock);
    INVENTORY::score(stock.stock, score);
    HISTORY::wrote(
      ::PULLED, stock.stock, INVENTORY::held().stocks[stock.stock]);
  }
}

}  // namespace

void SOUND::VIEWS::ROLL::HANDS::pull(
  GUI::Handle page, Whole row, const Pip &pip) {
  const Integer asked = Integer(pip.length) + grown(page, row, pip);
  const Whole length = ::grew(pip, asked - Integer(pip.length));
  if (pip.stock == NONE) return stretched(pip.index, length);
  if (pip.stock >= INVENTORY::held().stocks.size()) return;
  said(Integer(length) < asked ? TEXT::get(::STOPPED) : String());
  Vector<::Stretch> stocks;
  ::reaching(stocks, pip.stock).push_back({pip.index, length});
  const String plate = GUI::SAC::SEAT::named(board().c_str(), row);
  if (GUI::NGA::GET::selected(page, plate.c_str()))
    ::sharing(page, stocks, row, Integer(length) - Integer(pip.length));
  ::wrote(stocks);
}
