// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/carry.hpp>
#include <island/gui/seat.hpp>

#include "../../boards.hpp"
#include "piano.hands.hpp"
#include "piano.modes.hpp"
#include "piano.pips.hpp"
#include "piano.rows.get.hpp"

namespace {
using namespace SOUND;

auto boxed(
  const VIEWS::ROLL::Pip &pip, Flag struck,
  const VIEWS::ROLL::ROWS::Ladder &ladder) -> VIEWS::ROLL::Box {
  const VIEWS::ROLL::SYSTEMS::Place at = VIEWS::ROLL::SYSTEMS::placed(pip.at);
  const Float lane = at.y + ladder.lane(pip.pitch, pip.at);
  if (struck)
    return {
      {at.x, lane + VIEWS::ROLL::LIFT},
      {VIEWS::ROLL::SPACE, VIEWS::ROLL::SPACE}};
  return {{at.x, lane}, {VIEWS::ROLL::wide(pip.length), VIEWS::ROLL::TALL}};
}

VIEWS::Sided<Vector<VIEWS::ROLL::Box>> laid;
VIEWS::Sided<Flag> carried;
VIEWS::Sided<Whole> born;

void lay(GUI::Handle page, const String &id, const VIEWS::ROLL::Box &box) {
  if (!GUI::SAC::CARRY::GET::dragged(page, id.c_str()))
    GUI::set(page, id.c_str(), box.at);
  GUI::set(page, id.c_str(), box.size);
}

void placed(
  GUI::Handle page, const Vector<VIEWS::ROLL::Pip> &wanted, Whole kept) {
  const String board = VIEWS::ROLL::board();
  const Flag struck = VIEWS::ROLL::GET::staffed();
  const VIEWS::ROLL::ROWS::Ladder &ladder = VIEWS::ROLL::ROWS::GET::ladder();
  const Flag carrying = !GUI::SAC::CARRY::GET::carried(page).empty();
  if (VIEWS::reborn(::born()) || (::carried() && !carrying)) ::laid().clear();
  ::carried() = carrying;
  ::laid().resize(std::min(::laid().size(), kept));
  ::laid().resize(wanted.size());
  for (Whole row = 0; row < wanted.size(); ++row) {
    const VIEWS::ROLL::Box box = ::boxed(wanted[row], struck, ladder);
    const Flag unchanged = box == ::laid()[row];
    if (unchanged && !VIEWS::ROLL::HANDS::strayed(page, row, box.at)) continue;
    ::lay(page, GUI::SAC::SEAT::named(board.c_str(), row), box);
    ::laid()[row] = box;
  }
}

}  // namespace

auto SOUND::VIEWS::ROLL::boxed(const Pip &pip) -> Box {
  return ::boxed(pip, GET::staffed(), ROWS::GET::ladder());
}

auto SOUND::VIEWS::ROLL::shaded(const Pip &pip) -> Box {
  const Box box = boxed(pip);
  if (!GET::staffed()) return box;
  const Float inset = (SPACE - STEP) * HALF;
  return {{box.at.x + inset, box.at.y + inset}, {STEP, STEP}};
}

void SOUND::VIEWS::ROLL::seat(
  GUI::Handle page, const Vector<Pip> &wanted, const Vector<Pip> &shown) {
  dressed(page, wanted, shown);
  ::placed(page, wanted, shown.size());
  HEADS::seat(page, wanted);
  shadows(page);
}

auto SOUND::VIEWS::ROLL::wide(Whole length) -> Float {
  const SYSTEMS::Piece piece = SYSTEMS::cut(0, length).front();
  return std::max(piece.to - piece.from, LEAST / scaled());
}
