// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "views.attention.hpp"
#include "views.controls.hpp"
#include "views.internal.hpp"
#include "views.split.hpp"
#include "views.windows.internal.hpp"

namespace {
using namespace SOUND;
namespace WINDOWS = SOUND::VIEWS::WINDOWS;
namespace SPLIT = SOUND::VIEWS::SPLIT;
namespace ATTENTION = SOUND::VIEWS::ATTENTION;
using SPLIT::BELOW;
using SPLIT::UPPER;

constexpr Float UNMEASURED = 0.0f;

WINDOWS::Each<Vector<WINDOWS::Seen>> pending;

auto row(Whole region) -> Whole {
  return region == BELOW ? SPLIT::lower() : VIEWS::chosen();
}

void seen(GUI::Handle page, const String &board, WINDOWS::Carried &moved) {
  const GUI::NGA::Zoom zoom = GUI::NGA::GET::zoom(page, board.c_str());
  if (zoom.value <= ::UNMEASURED) return;
  for (const WINDOWS::Seen &one : moved.boards)
    if (one.board == board) return;
  moved.boards.push_back(
    {board, zoom, GUI::NGA::GET::pan(page, board.c_str())});
}

}  // namespace

auto SOUND::VIEWS::WINDOWS::lift(Whole region) -> Carried {
  const View &unit = registry()[::row(region)];
  Carried moved = {.row = ::row(region), .slot = ATTENTION::held(region)};
  const SPLIT::Turn turn(region == BELOW);
  ::seen(sheet(), String(unit.name) + "." + BOARD, moved);
  ::seen(sheet(), GET::board(unit), moved);
  if (unit.carry != nullptr) unit.carry(region, moved.facts);
  return moved;
}

void SOUND::VIEWS::WINDOWS::land(const Carried &moved) {
  const View &unit = registry()[moved.row];
  chosen() = moved.row;
  SPLIT::focus(UPPER);
  ATTENTION::hold(UPPER, moved.slot);
  if (unit.carried != nullptr) unit.carried(UPPER, moved.facts);
  ::pending() = moved.boards;
}

void SOUND::VIEWS::WINDOWS::settle() {
  Vector<Seen> &boards = ::pending();
  const GUI::Handle page = sheet();
  for (Whole at = boards.size(); at-- > 0;) {
    const STRING::Hot id = boards[at].board.c_str();
    if (GUI::GET::measured(page, id).w <= ::UNMEASURED) continue;
    GUI::NGA::set(page, id, boards[at].zoom);
    GUI::NGA::set(page, id, boards[at].pan);
    boards.erase(boards.begin() + at);
  }
}

auto SOUND::VIEWS::WINDOWS::pop(Whole region) -> Flag {
  const Stand home(HOME);
  if (::row(region) == NONE) return false;
  const Carried moved = lift(region);
  const Flag paired = SPLIT::lower() != NONE;
  if (paired && region == UPPER) land(lift(BELOW));
  if (paired) SPLIT::seat(SPLIT::SHUT);
  show();
  open(moved.row);
  const Stand away(AWAY);
  land(moved);
  front(AWAY);
  return true;
}
