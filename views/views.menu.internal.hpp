// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.hpp"

namespace SOUND::VIEWS::MENU {

constexpr STRING::Hot PANEL = "menu";
constexpr STRING::Hot ROWS = "menu.rows";

struct Raised {
  Vector<String> said;
  String claim;
  String hung;
  GUI::Position ask;
  GUI::Handle from = GUI::NONE;
  GUI::Handle on = GUI::NONE;
  Float rise = 0.0f;
};

auto raised() -> Raised &;

}  // namespace SOUND::VIEWS::MENU

namespace SOUND::VIEWS::MENU::SEAT {

void rows(GUI::Handle page);

void point(GUI::Handle page);

void hang(GUI::Handle page, STRING::Hot door);

}  // namespace SOUND::VIEWS::MENU::SEAT
