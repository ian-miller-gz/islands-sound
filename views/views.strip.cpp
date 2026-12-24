// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.attention.hpp"
#include "views.crumbs.hpp"
#include "views.frame.hpp"
#include "views.internal.hpp"
#include "views.lit.hpp"
#include "views.split.hpp"
#include "views.tools.hpp"

auto SOUND::VIEWS::icon(STRING::Hot view) -> String {
  return String(STRIP) + "." + view;
}

void SOUND::VIEWS::shed(const View &unit) {
  if (unit.shed != nullptr) unit.shed();
}

void SOUND::VIEWS::show(const View &unit, Flag on) {
  GUI::set(sheet(), unit.name, GUI::Visibility{on});
  if (!on) shed(unit);
}

void SOUND::VIEWS::show() {
  const Vector<View> &units = registry();
  for (Whole row = 0; row < units.size(); ++row) {
    const Flag on = units[row].panel ? standings()[row] : row == chosen();
    if (on || units[row].panel || row != SPLIT::lower())
      show(units[row], on);
    else
      GUI::set(sheet(), units[row].name, GUI::Visibility{false});
    if (units[row].panel || units[row].door != nullptr) continue;
    light(
      sheet(), icon(units[row].name),
      row == chosen() ? SPLIT::mark(SPLIT::UPPER) : PLAIN);
  }
}

auto SOUND::VIEWS::choose(const String &name) -> Flag {
  const Vector<View> &units = registry();
  for (Whole row = 0; row < units.size(); ++row)
    if (name == units[row].name && !units[row].panel) {
      SPLIT::focus(SPLIT::UPPER);
      chosen() = row;
      show();
      return true;
    }
  return false;
}

void SOUND::VIEWS::doors() {
  TOOLS::seat();
  for (const View &unit : registry())
    if (unit.door != nullptr) unit.door();
  ATTENTION::doors();
  CRUMBS::frame();
  WINDOWS::doors();
}

void SOUND::VIEWS::chose() {
  LIT::clear();
  const Vector<View> &units = registry();
  for (Whole row = 0; row < units.size(); ++row)
    if (
      !units[row].panel && units[row].door == nullptr &&
      GUI::GET::clicked(sheet(), icon(units[row].name).c_str()))
      choose(units[row].name);
}
