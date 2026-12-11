// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "piano.hands.hpp"

namespace {
using namespace SOUND;
namespace HANDS = SOUND::VIEWS::ROLL::HANDS;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

VIEWS::Sided<HANDS::Stroke> strokes;

void stood(HANDS::Stroke &now, const GUI::NGA::Ask &held) {
  const GUI::Position at = {held.x, held.y};
  if (!now.standing) now = {at, at, String(held.target), true, true, false};
  now.to = at;
}

}  // namespace

void SOUND::VIEWS::ROLL::HANDS::sense(GUI::Handle page) {
  Stroke &now = ::strokes();
  const String board = ROLL::board();
  now.lifted = false;
  const GUI::NGA::Ask held = GUI::NGA::GET::stroked(page, board.c_str());
  if (!held.board.empty()) return ::stood(now, held);
  now.lifted = now.standing;
  now.opened = now.opened && now.standing;
  now.standing = false;
}

auto SOUND::VIEWS::ROLL::HANDS::GET::stroke() -> const Stroke & {
  return ::strokes();
}

auto SOUND::VIEWS::ROLL::HANDS::crossed() -> Flag {
  const Stroke &hand = ::strokes();
  if (!hand.opened) return false;
  return SYSTEMS::GET::held(hand.from.y) != SYSTEMS::GET::held(hand.to.y);
}

auto SOUND::VIEWS::ROLL::HANDS::grown(
  GUI::Handle page, Whole row, const Pip &pip) -> Integer {
  if (crossed()) {
    const SYSTEMS::Place end = SYSTEMS::placed(pip.at + pip.length);
    const Float x = SYSTEMS::unwrapped({end.x, end.y}).x;
    return travelled(SYSTEMS::unwrapped(::strokes().to).x - x);
  }
  const Float x = GUI::GET::position(page, handle(row).c_str()).x;
  return travelled(x - resting(pip).x);
}
