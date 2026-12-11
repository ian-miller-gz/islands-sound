// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.tools.hpp"

void SOUND::VIEWS::TOOLS::sync(
  GUI::Handle page, STRING::Hot cell, Float &own, Shown &shown) {
  const Float stands = GUI::GET::value(page, cell);
  if (shown.known && stands != shown.value) own = stands;
  if (stands != own) GUI::set(page, cell, GUI::Value{own});
  shown = {own, true};
}
