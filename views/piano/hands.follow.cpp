// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/carry.hpp>
#include <island/gui/seat.hpp>

#include "piano.acts.hpp"
#include "piano.hands.hpp"
#include "piano.internal.hpp"
#include "piano.touch.hpp"

namespace {
using namespace SOUND;

VIEWS::Sided<Vector<VIEWS::ROLL::Pip>> following;

}  // namespace

void SOUND::VIEWS::ROLL::HANDS::followed(
  GUI::Handle page, const Vector<Pip> &wanted) {
  if (::following().empty()) return;
  const String board = ROLL::board();
  Vector<String> marks;
  for (Whole row = 0; row < wanted.size(); ++row)
    for (const Pip &pip : ::following())
      if (wanted[row].stock == pip.stock && wanted[row].index == pip.index) {
        marks.push_back(GUI::SAC::SEAT::named(board.c_str(), row));
        break;
      }
  GUI::SAC::CARRY::follow(page, marks);
  ::following().clear();
}

void SOUND::VIEWS::ROLL::follow(const Vector<Pip> &landed) {
  ::following().insert(::following().end(), landed.begin(), landed.end());
}

void SOUND::VIEWS::ROLL::steadied(
  GUI::Handle page, Vector<Pip> &wanted, const Vector<Flag> &kept) {
  const Flag free = HANDS::GET::hold().row == NONE && ::following().empty();
  if (free && kept.size() == wanted.size()) HANDS::restated(page, kept);
  HANDS::lift(wanted);
  HANDS::followed(page, wanted);
}
