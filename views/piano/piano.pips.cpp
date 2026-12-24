// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/carry.hpp>
#include <island/gui/seat.hpp>

#include "../../boards.hpp"
#include "piano.hands.hpp"
#include "piano.modes.hpp"
#include "piano.pips.hpp"
#include "sheet/sheet.hpp"

namespace {
using namespace SOUND;

VIEWS::Sided<Vector<VIEWS::ROLL::Box>> laid;
VIEWS::Sided<Flag> carried;
VIEWS::Sided<Whole> born;
VIEWS::Sided<VIEWS::ROLL::Seated> seated;

void written(Whole row, VIEWS::ROLL::Box &box) {
  const VIEWS::ROLL::SHEET::Seat *seat = VIEWS::ROLL::SHEET::GET::seat(row);
  if (seat != nullptr) box.at = {seat->x, seat->y};
}

constexpr Float APART = 1.0f;

auto parted(const VIEWS::ROLL::Box &box) -> GUI::Extent {
  const Float gap = ::APART / VIEWS::ROLL::scaled();
  const Float least = VIEWS::ROLL::LEAST / VIEWS::ROLL::scaled();
  if (VIEWS::ROLL::GET::staffed() || box.size.w < least + gap) return box.size;
  return {box.size.w - gap, box.size.h};
}

void lay(GUI::Handle page, const String &id, const VIEWS::ROLL::Box &box) {
  if (!GUI::SAC::CARRY::GET::dragged(page, id.c_str()))
    GUI::set(page, id.c_str(), box.at);
  GUI::set(page, id.c_str(), ::parted(box));
}

void placed(
  GUI::Handle page, const Vector<VIEWS::ROLL::Pip> &wanted, Whole kept,
  const Vector<Whole> &rows) {
  const String board = VIEWS::ROLL::board();
  const Flag paged = VIEWS::ROLL::papered();
  const Flag carrying = !GUI::SAC::CARRY::GET::carried(page).empty();
  if (VIEWS::reborn(::born()) || (::carried() && !carrying)) ::laid().clear();
  ::carried() = carrying;
  ::laid().resize(std::min(::laid().size(), kept));
  ::laid().resize(wanted.size());
  for (const Whole row : rows) {
    VIEWS::ROLL::Box box = VIEWS::ROLL::boxed(wanted[row]);
    if (paged && !carrying) ::written(row, box);
    const Flag unchanged = box == ::laid()[row];
    if (unchanged && !VIEWS::ROLL::HANDS::strayed(page, row, box.at)) continue;
    ::lay(page, GUI::SAC::SEAT::named(board.c_str(), row), box);
    ::laid()[row] = box;
  }
}

}  // namespace

void SOUND::VIEWS::ROLL::seat(
  GUI::Handle page, const Vector<Pip> &wanted, const Vector<Pip> &shown) {
  const Flag again = shown.size() != wanted.size();
  const Vector<Whole> rows = stirred(::seated(), wanted, again);
  if (rows.empty() && !again) return shadows(page);
  dressed(page, wanted, shown, rows);
  ::placed(page, wanted, shown.size(), rows);
  if (papered())
    SHED::heads();
  else
    HEADS::seat(page, wanted, rows);
  shadows(page);
}
