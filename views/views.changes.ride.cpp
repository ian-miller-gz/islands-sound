// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/window/backend.hpp>

#include "views.changes.internal.hpp"

void SOUND::VIEWS::CHANGES::beside(
  GUI::Handle page, const String &grip, const String &mark, Flag carries) {
  VIEWS::shaped(page, grip, WINDOW::MOVE);
  const String &leads = carries ? grip : mark, &rides = carries ? mark : grip;
  GUI::Position at = GUI::GET::position(page, leads.c_str());
  at.x += carries ? RIDDEN : -RIDDEN;
  GUI::set(page, rides.c_str(), at);
}
