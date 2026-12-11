// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../kind.hpp"
#include "../../text.hpp"
#include "trace.internal.hpp"

namespace {

constexpr STRING::Hot TIP = "menu.kinds.hint";

}  // namespace

auto SOUND::VIEWS::TRACE::kinded(
  GUI::Handle page, STRING::Hot door, STRING::Hot whose, Whole &kind) -> Flag {
  const Vector<Whole> awake = KIND::GET::awake();
  const Whole row = VIEWS::MENU::taken(whose);
  if (row < awake.size()) kind = awake[row];
  if (GUI::GET::clicked(page, door)) {
    Vector<String> rows;
    for (const Whole each : awake) rows.push_back(TEXT::get(KIND::shown(each)));
    VIEWS::MENU::raise(rows, whose, door);
    VIEWS::MENU::tips({TEXT::get(::TIP)});
  }
  GUI::set(page, door, GUI::Text{TEXT::get(KIND::shown(kind))});
  return row != NONE;
}
