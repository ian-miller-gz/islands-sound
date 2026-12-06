// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../kind.hpp"
#include "trace.internal.hpp"

auto SOUND::VIEWS::TRACE::kinded(
  GUI::Handle page, STRING::Hot door, STRING::Hot whose, Whole &kind) -> Flag {
  const Vector<Whole> awake = KIND::GET::awake();
  const Whole row = VIEWS::MENU::taken(whose);
  if (row < awake.size()) kind = awake[row];
  if (GUI::GET::clicked(page, door)) {
    Vector<String> rows;
    for (const Whole each : awake) rows.push_back(String(KIND::spoken(each)));
    VIEWS::MENU::raise(rows, whose, door);
  }
  GUI::set(page, door, GUI::Text{KIND::spoken(kind)});
  return row != NONE;
}
