// SPDX-License-Identifier: AGPL-3.0-or-later
#include "developer.panel.hpp"

void SOUND::VIEWS::DEVELOPER::flush(GUI::Handle page, GFX::Pass &pass) {
  LAID::page(page);
  if (standing()) LAID::over(page);
  GUI::flush(page, pass);
  if (standing()) LAID::back();
}

void SOUND::VIEWS::DEVELOPER::draw(GFX::Pass &pass) {
  if (!standing() || panel() == GUI::NONE) return;
  PANEL::outlines();
  PANEL::tip();
  GUI::flush(panel(), pass);
}
