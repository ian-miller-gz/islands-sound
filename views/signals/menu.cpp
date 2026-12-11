// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>

#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>

#include "../../inventory.hpp"
#include "../../shape.hpp"
#include "../../text.hpp"
#include "signals.bend.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot ERASES = "menu.signals.delete";
constexpr STRING::Hot SHAPED = "shape";
constexpr STRING::Hot WHOSE = "signals";

struct Offer {
  Whole shape = NONE;
  STRING::Hot word = "";
};

constexpr Offer OFFERS[] = {
  {SHAPE::HOLD, "menu.signals.step"},
  {SHAPE::LINE, "menu.signals.line"},
  {SHAPE::RISE, "menu.signals.rise"},
  {SHAPE::FALL, "menu.signals.fall"},
  {SHAPE::EASE, "menu.signals.ease"}};

Whole about = NONE;

auto mates(Whole row) -> Vector<Whole> {
  const Vector<Whole> rows = VIEWS::SIGNALS::chosen();
  if (std::find(rows.begin(), rows.end(), row) == rows.end()) return {row};
  return rows;
}

auto worded(VIEWS::TOOLTIPS::Reading said) -> Vector<String> {
  Vector<String> rows;
  for (const ::Offer &offer : ::OFFERS) rows.push_back(said(offer.word));
  rows.push_back(said(::ERASES));
  return rows;
}

auto standing(Whole row) -> Whole {
  const VIEWS::SIGNALS::Point &drawn = VIEWS::SIGNALS::shown()[row];
  const Whole shape = INVENTORY::shape(drawn.stock, drawn.index);
  for (Whole at = 0; at < std::size(::OFFERS); ++at)
    if (::OFFERS[at].shape == shape) return at;
  return NONE;
}

void shaped(const Vector<Whole> &rows, Whole shape) {
  const Vector<VIEWS::SIGNALS::Point> &drawn = VIEWS::SIGNALS::shown();
  HISTORY::begin();
  for (const Whole row : rows) {
    const Whole stock = drawn[row].stock;
    HISTORY::take(stock, INVENTORY::held().stocks[stock]);
    INVENTORY::shape(stock, drawn[row].index, shape);
    HISTORY::wrote(::SHAPED, stock, INVENTORY::held().stocks[stock]);
  }
  HISTORY::end();
}

void took(GUI::Handle page, Whole taken, Whole asked) {
  const Vector<Whole> rows = ::mates(asked);
  if (taken >= std::size(::OFFERS))
    return (void)VIEWS::SIGNALS::erase(page, rows);
  ::shaped(rows, ::OFFERS[taken].shape);
}

}  // namespace

void SOUND::VIEWS::SIGNALS::menu() {
  const GUI::Handle page = document();
  const GUI::NGA::Ask ask = GUI::NGA::GET::asked(page);
  if (BEND::menu(ask)) return;
  if (::about != NONE) {
    const Whole asked = ::about;
    const Whole taken = VIEWS::MENU::taken(::WHOSE);
    if (taken != NONE) {
      ::about = NONE;
      return ::took(page, taken, asked);
    }
    if (!VIEWS::MENU::standing()) ::about = NONE;
  }
  if (ask.board.empty() || ask.board != board()) return;
  const Whole row = GUI::SAC::SEAT::row(String(ask.target), board().c_str());
  if (row >= shown().size() || shown()[row].index == NONE) return;
  ::about = row;
  VIEWS::MENU::raise(
    ::worded(TEXT::get), ask.x, ask.y, ::WHOSE, ::standing(row));
  VIEWS::MENU::tips(::worded(VIEWS::TOOLTIPS::filled));
}
