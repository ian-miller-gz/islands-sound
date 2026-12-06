// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "../views.menu.acts.hpp"
#include "params.panels.hpp"

namespace {
using namespace SOUND;
Whole held = NONE;
}  // namespace

auto SOUND::VIEWS::RACK::asked() -> Whole {
  const GUI::Handle page = VIEWS::document();
  const GUI::NGA::Ask ask = GUI::NGA::GET::asked(page);
  const String target = ask.asked ? String(ask.target) : MENU::GET::door();
  if (target.empty()) return ::held;
  const Whole row = pointed(planned(page), target);
  if (row != NONE) ::held = row;
  return ::held;
}
