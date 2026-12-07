// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>

#include <island/gui/carry.hpp>
#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>

#include "../../boards.hpp"
#include "../../inventory.hpp"
#include "../../score.hpp"
#include "piano.acts.hpp"
#include "piano.hands.hpp"

namespace {
using namespace SOUND;
namespace HANDS = SOUND::VIEWS::ROLL::HANDS;

constexpr STRING::Hot MOVED = "move";
constexpr STRING::Hot PULLED = "stretch";
constexpr STRING::Hot STOPPED = "piano.notice.stopped",
                      MET = "piano.notice.met";

VIEWS::Sided<Vector<VIEWS::ROLL::Pip>> following;
Flag pulling = false;

struct Hold {
  Whole row = NONE;
  VIEWS::ROLL::Pip pip;
  Integer crossing = 0;
};
VIEWS::Sided<Hold> holding;

auto plate(Whole row) -> String {
  return GUI::SAC::SEAT::named(VIEWS::ROLL::board().c_str(), row);
}

auto crossing(const VIEWS::ROLL::Pip &pip) -> Integer {
  const Score &opened = INVENTORY::held().stocks[pip.stock].score;
  if (pip.index >= opened.notes.size()) return 0;
  return Integer(opened.notes[pip.index].at) - Integer(pip.at);
}

auto inside(Whole at, Integer by) -> Whole {
  const Integer wanted = Integer(at) + by;
  return wanted <= 0 ? 0 : Whole(wanted);
}

void grabbed(GUI::Handle page) {
  const STRING::Cold box = GUI::SAC::CARRY::GET::carried(page);
  if (box.empty()) {
    ::holding() = {};
    return;
  }
  if (::holding().row != NONE) return;
  const String board = VIEWS::ROLL::board();
  const Whole row = GUI::SAC::SEAT::row(String(box), board.c_str());
  const Vector<VIEWS::ROLL::Pip> &drawn = VIEWS::ROLL::plates();
  if (row >= drawn.size()) return;
  const VIEWS::ROLL::Pip &pip = drawn[row];
  if (pip.index == NONE) return;
  if (pip.stock == NONE) {
    if (pip.index < VIEWS::ROLL::loose().size()) ::holding() = {row, pip, 0};
    return;
  }
  if (pip.stock >= INVENTORY::held().stocks.size()) return;
  if (pip.index >= INVENTORY::held().stocks[pip.stock].score.notes.size())
    return;
  ::holding() = {row, pip, ::crossing(pip)};
}

struct Fall {
  Whole stock = NONE;
  Vector<SCORE::Landing> landings;
};

auto grouped(Vector<::Fall> &falls, Whole stock) -> Vector<SCORE::Landing> & {
  for (::Fall &fall : falls)
    if (fall.stock == stock) return fall.landings;
  falls.push_back({stock, {}});
  return falls.back().landings;
}

auto handed(const Vector<GUI::SAC::CARRY::Drop> &landings, const Hold &hold)
  -> const GUI::SAC::CARRY::Drop * {
  if (hold.row == NONE) return nullptr;
  for (const GUI::SAC::CARRY::Drop &landing : landings)
    if (
      GUI::SAC::SEAT::row(String(landing.id), VIEWS::ROLL::board().c_str()) ==
      hold.row)
      return &landing;
  return nullptr;
}

void fell(
  Vector<::Fall> &falls, Vector<VIEWS::ROLL::Fallen> &fallen, const Hold &hold,
  const HANDS::Shift &shift, const GUI::SAC::CARRY::Drop &landing) {
  const Whole row =
    GUI::SAC::SEAT::row(String(landing.id), VIEWS::ROLL::board().c_str());
  const Vector<VIEWS::ROLL::Pip> &drawn = VIEWS::ROLL::plates();
  const Flag leader = row == hold.row;
  if (!leader && row >= drawn.size()) return;
  const VIEWS::ROLL::Pip pip = leader ? hold.pip : drawn[row];
  if (pip.index == NONE) return;
  const Whole landed = HANDS::moved(pip.at, shift.at);
  if (pip.stock == NONE)
    return fallen.push_back(
      {pip.index, landed, HANDS::raised(pip, shift.rows, landed)});
  if (pip.stock >= INVENTORY::held().stocks.size()) return;
  if (pip.index >= INVENTORY::held().stocks[pip.stock].score.notes.size())
    return;
  ::grouped(falls, pip.stock)
    .push_back(
      {pip.index, ::inside(landed, leader ? hold.crossing : ::crossing(pip)),
       HANDS::raised(pip, shift.rows, landed)});
}

auto walled(
  const Vector<GUI::SAC::CARRY::Drop> &landings, const Hold &hold,
  const GUI::SAC::CARRY::Drop &hand) -> HANDS::Shift {
  HANDS::Shift shift = HANDS::shifted(hold.pip, hand);
  const Vector<VIEWS::ROLL::Pip> &drawn = VIEWS::ROLL::plates();
  Vector<VIEWS::ROLL::Pip> seated;
  for (const GUI::SAC::CARRY::Drop &landing : landings) {
    const Whole row =
      GUI::SAC::SEAT::row(String(landing.id), VIEWS::ROLL::board().c_str());
    if (row != hold.row && row >= drawn.size()) continue;
    const VIEWS::ROLL::Pip pip = row == hold.row ? hold.pip : drawn[row];
    if (pip.index != NONE && pip.stock != NONE) seated.push_back(pip);
  }
  if (seated.empty()) return shift;
  const Integer kept = HANDS::walled(seated, shift.at);
  VIEWS::ROLL::said(
    kept == shift.at ? String() : TEXT::get(VIEWS::ROLL::WALLED));
  shift.at = kept;
  return shift;
}

void dropped(GUI::Handle page) {
  const Vector<GUI::SAC::CARRY::Drop> landings =
    GUI::SAC::CARRY::GET::dropped(page);
  if (landings.empty()) return;
  const Hold hold = ::holding();
  ::holding() = {};
  const GUI::SAC::CARRY::Drop *hand = ::handed(landings, hold);
  if (hand == nullptr) return;
  const HANDS::Shift shift = ::walled(landings, hold, *hand);
  Vector<::Fall> falls;
  Vector<VIEWS::ROLL::Fallen> fallen;
  for (const GUI::SAC::CARRY::Drop &landing : landings)
    ::fell(falls, fallen, hold, shift, landing);
  if (shift.at == 0 && shift.rows == 0 && fallen.empty()) return;
  HISTORY::begin();
  for (const ::Fall &fall : falls) {
    Score score = INVENTORY::held().stocks[fall.stock].score;
    const Vector<Whole> landed = SCORE::land(score, fall.landings);
    if (landed.empty()) continue;
    VIEWS::ROLL::took(fall.stock);
    INVENTORY::score(fall.stock, score);
    HISTORY::wrote(::MOVED, fall.stock, INVENTORY::held().stocks[fall.stock]);
    for (Whole one = 0; one < landed.size(); ++one)
      if (landed[one] != NONE)
        ::following().push_back({fall.stock, landed[one]});
  }
  VIEWS::ROLL::follow(VIEWS::ROLL::land(page, fallen));
  HISTORY::end();
}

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

auto lengthened(const VIEWS::ROLL::Pip &pip, Float x) -> Whole {
  return ::grew(pip, HANDS::travelled(x - HANDS::resting(pip.length)));
}

void pulled(GUI::Handle page, Whole row, const VIEWS::ROLL::Pip &pip, Float x) {
  const Whole length = ::lengthened(pip, x);
  const Integer asked =
    Integer(pip.length) + HANDS::travelled(x - HANDS::resting(pip.length));
  VIEWS::ROLL::said(Integer(length) < asked ? TEXT::get(::STOPPED) : String());
  Vector<::Stretch> stocks;
  ::reaching(stocks, pip.stock).push_back({pip.index, length});
  if (GUI::NGA::GET::selected(page, ::plate(row).c_str()))
    ::sharing(page, stocks, row, Integer(length) - Integer(pip.length));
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

void lifted(Vector<VIEWS::ROLL::Pip> &wanted) {
  if (::holding().row == NONE) return;
  for (auto slot = wanted.begin(); slot != wanted.end(); ++slot)
    if (
      slot->stock == ::holding().pip.stock &&
      slot->index == ::holding().pip.index && slot->at == ::holding().pip.at) {
      wanted.erase(slot);
      break;
    }
  VIEWS::ROLL::Pip ghost = ::holding().pip;
  ghost.index = NONE;
  const Whole row = std::min<Whole>(::holding().row, wanted.size());
  wanted.insert(std::next(wanted.begin(), Integer(row)), ghost);
}

void followed(GUI::Handle page, const Vector<VIEWS::ROLL::Pip> &wanted) {
  if (::following().empty()) return;
  Vector<String> marks;
  for (Whole row = 0; row < wanted.size(); ++row)
    for (const VIEWS::ROLL::Pip &pip : ::following())
      if (wanted[row].stock == pip.stock && wanted[row].index == pip.index) {
        marks.push_back(::plate(row));
        break;
      }
  GUI::SAC::CARRY::follow(page, marks);
  ::following().clear();
}

}  // namespace

void SOUND::VIEWS::ROLL::hands() {
  const GUI::Handle page = document();
  const Vector<Pip> &drawn = plates();
  const Flag rested = ROLL::drawn();
  Flag moving = false;
  for (Whole row = 0; row < drawn.size() && !rested; ++row) {
    if (drawn[row].index == NONE) continue;
    if (!GUI::GET::moved(page, HANDS::handle(row).c_str())) continue;
    if (!::pulling) {
      HISTORY::begin();
      ::pulling = true;
    }
    moving = true;
    const Float x = GUI::GET::position(page, HANDS::handle(row).c_str()).x;
    if (drawn[row].stock == NONE)
      stretched(drawn[row].index, ::lengthened(drawn[row], x));
    else if (drawn[row].stock < INVENTORY::held().stocks.size())
      ::pulled(page, row, drawn[row], x);
  }
  if (!moving && ::pulling) {
    HISTORY::end();
    ::pulling = false;
  }
  if (rested) return HANDS::grip(page, drawn);
  grasped(page);
  ::dropped(page);
  ::grabbed(page);
  HANDS::erased(page);
  HANDS::grip(page, drawn);
}

auto SOUND::VIEWS::ROLL::HANDS::held() -> Pip {
  return ::holding().row == NONE ? Pip{} : ::holding().pip;
}

void SOUND::VIEWS::ROLL::follow(const Vector<Pip> &landed) {
  ::following().insert(::following().end(), landed.begin(), landed.end());
}

void SOUND::VIEWS::ROLL::steadied(
  GUI::Handle page, Vector<Pip> &wanted, const Vector<Flag> &kept) {
  const Flag free = ::holding().row == NONE && ::following().empty();
  if (free && kept.size() == wanted.size()) HANDS::restated(page, kept);
  ::lifted(wanted);
  ::followed(page, wanted);
}
