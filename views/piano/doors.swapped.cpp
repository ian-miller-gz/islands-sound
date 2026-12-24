// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "piano.internal.hpp"
#include "piano.notation.hpp"
#include "piano.park.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;

auto seen() -> VIEWS::LANE::Sight {
  const GUI::Handle page = VIEWS::document();
  const String board = ROLL::board();
  return {
    GUI::NGA::GET::pan(page, board.c_str()),
    GUI::NGA::GET::zoom(page, board.c_str())};
}

void restored(const VIEWS::LANE::Sight &sight) {
  if (sight.zoom.value <= VIEWS::LANE::UNSEEN) return ROLL::owe();
  const GUI::Handle page = VIEWS::document();
  const String board = ROLL::board();
  GUI::NGA::set(page, board.c_str(), sight.zoom);
  ROLL::bound();
  GUI::NGA::set(page, board.c_str(), sight.pan);
}

}  // namespace

void SOUND::VIEWS::ROLL::swapped(Whole drawing) {
  const Flag paged = papered();
  if (!paged) faced().lined = ::seen();
  drawn(drawing);
  if (papered()) return owe();
  if (paged) ::restored(faced().lined);
}
