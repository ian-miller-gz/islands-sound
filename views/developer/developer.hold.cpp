// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/graphics/windows.hpp>

#include "../views.internal.hpp"
#include "../views.windows.hpp"
#include "developer.internal.hpp"

namespace {
using namespace SOUND;
namespace DEVELOPER = SOUND::VIEWS::DEVELOPER;

constexpr STRING::Hot PAGE = "developer.page";
constexpr STRING::Hot PARTS[] = {"developer.head", "developer.plate"};
constexpr STRING::Hot CHROME = "islands.splash", CHROMED = "shell";
constexpr Float BAND = 36.0f;

Flag handling = false;

auto pointed(GUI::Position &at) -> Flag {
  const INPUT::Pointer &pointer = INPUT::GET::pointer();
  const GFX::Viewport view = GFX::WINDOWS::MAIN::viewport();
  const GUI::Extent size = GUI::GET::measured(DEVELOPER::panel(), ::PAGE);
  if (pointer.window != 0 || view.w <= 0.0f || view.h <= 0.0f) return false;
  at = {
    (pointer.x - view.x) / view.w * size.w,
    (pointer.y - view.y) / view.h * size.h};
  return at.x >= 0.0f && at.x < size.w && at.y >= 0.0f && at.y < size.h;
}

auto within(const GUI::Position &at, STRING::Hot id) -> Flag {
  const GUI::Handle panel = DEVELOPER::panel();
  if (!GUI::GET::visibility(panel, id)) return false;
  const GUI::Position corner = GUI::GET::origin(panel, id);
  const GUI::Extent size = GUI::GET::measured(panel, id);
  return at.x >= corner.x && at.x < corner.x + size.w && at.y >= corner.y &&
         at.y < corner.y + size.h;
}

auto chromed(const GUI::Position &at) -> Flag {
  const GUI::Handle chrome = GUI::GET::document(::CHROME);
  return at.y < ::BAND && chrome != GUI::NONE &&
         GUI::GET::visibility(chrome, ::CHROMED);
}

auto wanted() -> Flag {
  GUI::Position at;
  if (GUI::GET::held(DEVELOPER::panel())) return true;
  if (!::pointed(at)) return false;
  for (STRING::Hot part : ::PARTS)
    if (::within(at, part)) return true;
  return DEVELOPER::PICK::standing() && !::chromed(at);
}

auto pressing() -> Flag {
  const GUI::Handle twin = VIEWS::SPLIT::second();
  return GUI::GET::held(VIEWS::sheet()) ||
         (twin != GUI::NONE && GUI::GET::held(twin));
}

auto pressed() -> Flag {
  const GUI::Handle twin = VIEWS::SPLIT::second();
  return GUI::GET::pressed(VIEWS::sheet()) ||
         (twin != GUI::NONE && GUI::GET::pressed(twin));
}

}  // namespace

auto SOUND::VIEWS::DEVELOPER::hold() -> Flag {
  const GUI::Handle panel = DEVELOPER::panel();
  if (panel == GUI::NONE) return false;
  const WINDOWS::Stand home(WINDOWS::HOME);
  GUI::place(panel, GFX::WINDOWS::MAIN::viewport());
  const Flag mine = GUI::GET::claimed() == panel, wants = ::wanted();
  if (wants == mine) return mine;
  if (wants && ::pressing()) return false;
  GUI::claim(panel, wants);
  return wants;
}

auto SOUND::VIEWS::DEVELOPER::handed() -> Flag {
  const GUI::Handle panel = DEVELOPER::panel();
  if (panel == GUI::NONE) return ::handling = false;
  const WINDOWS::Stand home(WINDOWS::HOME);
  const Flag aimed =
    GUI::GET::claimed() == panel || !String(GUI::GET::hover(panel)).empty();
  if (GUI::GET::pressed(panel) && aimed || PICK::standing())
    ::handling = true;
  else if (::pressed() || WINDOWS::fronted() != WINDOWS::HOME)
    ::handling = false;
  return ::handling;
}
