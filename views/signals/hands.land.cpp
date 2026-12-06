// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/seat.hpp>

#include "../../inventory.hpp"
#include "signals.land.hpp"

namespace {
using namespace SOUND;
using VIEWS::SIGNALS::Fall;

Vector<VIEWS::SIGNALS::Point> following;

constexpr STRING::Hot MOVED = "move";
constexpr STRING::Hot NUDGED = "nudge";

auto handed(const Vector<GUI::SAC::CARRY::Drop> &drops, Whole row)
  -> const GUI::SAC::CARRY::Drop * {
  const String board = VIEWS::SIGNALS::board();
  for (const GUI::SAC::CARRY::Drop &drop : drops)
    if (GUI::SAC::SEAT::row(String(drop.id), board.c_str()) == row)
      return &drop;
  return nullptr;
}

void kept(const Fall &fall) {
  if (fall.bend == 0.0f) return;
  INVENTORY::bend(
    fall.stock, VIEWS::SIGNALS::covered(fall.stock, fall.local), fall.bend);
}

void wrote(const Vector<Fall> &falls, STRING::Hot act) {
  HISTORY::begin();
  for (const Fall &fall : falls) {
    HISTORY::take(fall.stock, INVENTORY::held().stocks[fall.stock]);
    INVENTORY::erase(fall.stock, fall.index);
  }
  for (const Fall &fall : falls) {
    VIEWS::SIGNALS::write(fall.stock, {fall.local, fall.value, fall.shape});
    ::kept(fall);
    HISTORY::wrote(act, fall.stock, INVENTORY::held().stocks[fall.stock]);
    ::following.push_back(
      {fall.stock, NONE, fall.at, 0, fall.value, fall.shape});
  }
  HISTORY::end();
}

}  // namespace

void SOUND::VIEWS::SIGNALS::land(
  GUI::Handle page, const Point &held, Whole row) {
  const Vector<GUI::SAC::CARRY::Drop> drops =
    GUI::SAC::CARRY::GET::dropped(page);
  const GUI::SAC::CARRY::Drop *hand = ::handed(drops, row);
  if (hand == nullptr) return;
  land(fallen(drops, held, row, shifted(*hand, held)), ::MOVED);
}

void SOUND::VIEWS::SIGNALS::land(const Vector<Fall> &falls, STRING::Hot act) {
  ::wrote(falls, act);
}

void SOUND::VIEWS::SIGNALS::nudge(GUI::Handle page, const Shift &shift) {
  if (!GUI::SAC::CARRY::GET::carried(page).empty()) return;
  const Vector<Fall> falls = fallen(chosen(), shift);
  if (!falls.empty()) land(falls, ::NUDGED);
}

void SOUND::VIEWS::SIGNALS::followed(
  GUI::Handle page, const Vector<Point> &wanted) {
  if (::following.empty()) return;
  Vector<String> marks;
  for (Whole row = 0; row < wanted.size(); ++row)
    for (const Point &point : ::following)
      if (wanted[row].stock == point.stock && wanted[row].at == point.at) {
        marks.push_back(GUI::SAC::SEAT::named(board().c_str(), row));
        break;
      }
  GUI::SAC::CARRY::follow(page, marks);
  ::following.clear();
}
