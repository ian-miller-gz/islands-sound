// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/graphics/windows.hpp>

#include "views.attention.hpp"
#include "views.draw.hpp"
#include "views.internal.hpp"
#include "views.menu.acts.hpp"
#include "views.split.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot LAYOUT = "sound.gui";

auto running(Whole row) -> Flag {
  const Flag on = VIEWS::standings()[row] || row == VIEWS::chosen();
  return on && VIEWS::registry()[row].run != nullptr &&
         !VIEWS::SPLIT::RELAY::still(row);
}

void regions() {
  const VIEWS::WINDOWS::Regional regional;
  VIEWS::SPLIT::frame();
}

void run(Whole row) {
  if (VIEWS::registry()[row].panel) return VIEWS::ATTENTION::run(row);
  const VIEWS::WINDOWS::Regional regional;
  const VIEWS::Hearing hearing(VIEWS::SPLIT::UPPER);
  VIEWS::ATTENTION::run(row);
  VIEWS::WINDOWS::settle();
}

}  // namespace

auto SOUND::VIEWS::open(STRING::Hot assets) -> Status {
  ICONS::create();
  settled();
  sheet() = GUI::mount(assets, ::LAYOUT);
  if (sheet() == GUI::NONE) return 1;
  GUI::wary(true);
  GUI::level(true);
  SPLIT::mount(assets, ::LAYOUT);
  WINDOWS::mount(assets);
  Vector<View> &units = registry();
  for (Whole row = 0; row < units.size(); ++row) {
    standings()[row] = units[row].panel;
    if (units[row].opening && !units[row].panel) chosen() = row;
    if (units[row].seat != nullptr) units[row].seat();
  }
  show();
  return 0;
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

void SOUND::VIEWS::frame() {
  if (sheet() == GUI::NONE) return;
  dressed();
  rebirth();
  glide();
  WINDOWS::keyed();
  const GFX::Viewport viewport = GFX::WINDOWS::MAIN::viewport();
  GUI::place(sheet(), viewport);
  lift();
  polled();
  WINDOWS::fronting();
  chose();
  deck();
  column();
  ::regions();
  ATTENTION::frame();
  wheeled();
  MENU::frame();
  MENU::keys();
  file();
  exporting();
  settings();
  scan();
  presets();
  recovery();
  doors();
  for (Whole row = 0; row < registry().size(); ++row)
    if (::running(row)) ::run(row);
  show();
  draw(viewport);
}

void SOUND::VIEWS::close() {
  WINDOWS::shut();
  if (sheet() != GUI::NONE) GUI::remove(sheet());
  sheet() = GUI::NONE;
}
