// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/graphics/windows.hpp>

#include "../text.hpp"
#include "views.internal.hpp"
#include "views.tooltips.hpp"
#include "views.split.hpp"
#include "views.split.internal.hpp"
#include "views.windows.internal.hpp"

namespace {
using namespace SOUND;
namespace WINDOWS = SOUND::VIEWS::WINDOWS;

constexpr STRING::Hot TITLE = "windows.away.title";
constexpr Whole WIDE = 960, DEEP = 600;

Whole out = GFX::WINDOWS::FIRST;
Whole born = 0;
String stem;

void loaded() {
  const String name = ::stem + WINDOWS::NAMES[WINDOWS::AWAY];
  VIEWS::sheet() = GUI::load(name.c_str(), VIEWS::SPLIT::layout());
  if (TEXT::lay(VIEWS::sheet())) VIEWS::TOOLTIPS::lay(VIEWS::sheet());
  ::born += 1;
  WINDOWS::dressed() = false;
}

}  // namespace

void SOUND::VIEWS::WINDOWS::mount(STRING::Hot assets) { ::stem = assets; }

auto SOUND::VIEWS::WINDOWS::asked() -> Flag {
  return ::out != GFX::WINDOWS::FIRST && GFX::WINDOWS::GET::asked(::out);
}

auto SOUND::VIEWS::WINDOWS::standing() -> Flag {
  return asked() && GFX::WINDOWS::GET::standing(::out);
}

auto SOUND::VIEWS::WINDOWS::number() -> Whole {
  return current() == HOME ? GFX::WINDOWS::FIRST : ::out;
}

auto SOUND::VIEWS::WINDOWS::generation() -> Whole { return ::born; }

void SOUND::VIEWS::WINDOWS::open(Whole row) {
  const Stand stand(AWAY);
  if (!asked()) {
    ::out = GFX::WINDOWS::open(TEXT::get(::TITLE).c_str(), ::WIDE, ::DEEP);
    ::loaded();
    SPLIT::mount();
    SPLIT::restore(SPLIT::SHUT, SPLIT::SHUT);
  }
  chosen() = row;
  SPLIT::focus(SPLIT::UPPER);
  stood() = {};
}

auto SOUND::VIEWS::WINDOWS::revived() -> Flag {
  if (GUI::GET::generation(sheet()) != 0) return false;
  ::loaded();
  fresh() = true;
  return true;
}

void SOUND::VIEWS::WINDOWS::shut() {
  GFX::WINDOWS::MAIN::hold(false);
  if (::out != GFX::WINDOWS::FIRST) GFX::WINDOWS::shut(::out);
  ::out = GFX::WINDOWS::FIRST;
  const Stand stand(AWAY);
  if (sheet() != GUI::NONE) GUI::remove(sheet());
  sheet() = GUI::NONE;
  SPLIT::unmount();
  front(HOME);
}

auto SOUND::VIEWS::WINDOWS::face() -> GUI::Handle {
  const Stand stand(HOME);
  return SPLIT::home();
}

auto SOUND::VIEWS::WINDOWS::tended() -> Flag {
  if (::out == GFX::WINDOWS::FIRST) return false;
  if (GFX::WINDOWS::GET::closing(::out) || !asked()) shut();
  return standing();
}
