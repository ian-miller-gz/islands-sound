// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../commands.hpp"
#include "../../text.hpp"
#include "../views.tooltips.hpp"
#include "outtakes.hpp"

namespace {
using namespace SOUND;
using SOUND::VIEWS::ARRANGEMENT::OUTTAKES::Plate;

constexpr STRING::Hot WHOSE = "outtakes";
constexpr STRING::Hot ROWS[] = {"menu.outtake.use", "menu.outtake.delete"};
constexpr Whole USE = 0;

Plate about;

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::OUTTAKES::asked(
  const GUI::Position &at, const GUI::NGA::Ask &ask) -> Flag {
  const Whole row = pressed(at.x, at.y);
  if (row == NONE) return false;
  ::about = plates()[row];
  MENU::raise(
    {TEXT::get(::ROWS[0]), TEXT::get(::ROWS[1])}, ask.x, ask.y, ::WHOSE);
  MENU::tips(TOOLTIPS::filled(::ROWS));
  return true;
}

void SOUND::VIEWS::ARRANGEMENT::OUTTAKES::menu() {
  const Whole row = MENU::taken(::WHOSE);
  if (row == NONE) return;
  const Plate one = ::about;
  if (row == ::USE)
    COMMANDS::used(one.track, one.lane, one.out);
  else
    COMMANDS::discarded(one.track, one.lane, one.out);
}
