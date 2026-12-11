// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "../text.hpp"
#include "views.changes.hpp"
#include "views.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot ERASES = "menu.timing.delete";
constexpr STRING::Hot WHOSE = "timing";

VIEWS::CHANGES::Mark asking;

}  // namespace

void SOUND::VIEWS::CHANGES::asked(const Vector<Mark> &marks) {
  if (::asking.erase != nullptr) {
    const Whole row = MENU::taken(::WHOSE);
    if (row != NONE) ::asking.erase(::asking.at);
    if (row != NONE || !MENU::standing()) ::asking = {};
    return;
  }
  const GUI::NGA::Ask ask = GUI::NGA::GET::asked(document());
  if (!ask.asked || !ask.board.empty()) return;
  for (const Mark &mark : marks) {
    if (ask.target != mark.id) continue;
    ::asking = mark;
    MENU::raise({TEXT::get(::ERASES)}, ask.x, ask.y, ::WHOSE);
    return MENU::tips({TOOLTIPS::filled(::ERASES)});
  }
}
