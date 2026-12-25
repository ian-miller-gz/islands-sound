// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../text.hpp"
#include "views.frame.hpp"
#include "views.hotkeys.hpp"
#include "views.motion.hpp"
#include "views.plates.hpp"
#include "views.settings.colours.hpp"
#include "views.settings.hpp"
#include "views.settings.tabs.hpp"
#include "views.trial.hpp"
#include "views.windows.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot DOOR = "settings";
constexpr STRING::Hot ASK = "settings.ask";
constexpr STRING::Hot OWN = "settings.own";
constexpr STRING::Hot SHADE = "settings.shade";
constexpr STRING::Hot CLOSE = "settings.close";
constexpr STRING::Hot FOLLOWS = "settings.own.follows";
constexpr STRING::Hot OWNS = "settings.own.owns";
constexpr STRING::Hot LIGHT = "settings.shade.light";
constexpr STRING::Hot DARK = "settings.shade.dark";
constexpr STRING::Hot NOTE = "settings.theme.note";
constexpr STRING::Hot NOTED = "settings.theme.note.owns";
constexpr STRING::Hot FOLLOWED = "settings.theme.note.follows";
constexpr STRING::Hot SUMMONS = "settings";

[[maybe_unused]] const Flag listed = VIEWS::HOTKEYS::take(
  {VIEWS::HOTKEYS::FAMILY::SESSION, ::SUMMONS, VIEWS::SETTINGS::SUMMONED});

GUI::Theme pending = GUI::LIGHT;
Flag flipping = false;

void raised(GUI::Handle page, Flag on) {
  GUI::set(page, ::ASK, GUI::Visibility{on});
  if (on) return VIEWS::TABS::paged(page, VIEWS::TABS::THEME);
  VIEWS::COLOURS::keep();
}

void summoned(GUI::Handle page, Flag on) {
  ::raised(page, on);
  if (on) GUI::edit(page, ::OWN);
}

void worded(GUI::Handle page) {
  const Flag own = VIEWS::owned();
  GUI::set(page, ::OWN, GUI::Text{TEXT::get(own ? ::OWNS : ::FOLLOWS)});
  GUI::set(page, ::NOTE, GUI::Text{TEXT::get(own ? ::NOTED : ::FOLLOWED)});
  GUI::set(
    page, ::SHADE,
    GUI::Text{TEXT::get(GUI::GET::theme() == GUI::DARK ? ::DARK : ::LIGHT)});
}

void pressed(GUI::Handle page) {
  if (GUI::GET::clicked(page, ::OWN)) VIEWS::owned(!VIEWS::owned());
  if (!GUI::GET::clicked(page, ::SHADE)) return;
  VIEWS::TRIAL::release();
  VIEWS::shaded(GUI::GET::theme() == GUI::DARK ? GUI::LIGHT : GUI::DARK);
}

}  // namespace

void SOUND::VIEWS::shaded(GUI::Theme shade) {
  ::pending = shade;
  ::flipping = true;
}

void SOUND::VIEWS::dressed() {
  if (::flipping) {
    const GUI::Handle page = document();
    const Flag standing = GUI::GET::visibility(page, ::ASK);
    const String reached = GUI::GET::editing(page);
    GUI::theme(::pending);
    if (standing) ::raised(page, true);
    if (!reached.empty()) GUI::edit(page, reached.c_str(), false);
  }
  ::flipping = false;
  WINDOWS::lay();
  remembered();
}

void SOUND::VIEWS::SETTINGS::raise() { ::summoned(document(), true); }

auto SOUND::VIEWS::asking() -> Flag {
  return GUI::GET::visibility(document(), ::ASK);
}

void SOUND::VIEWS::settings() {
  const GUI::Handle page = document();
  const Flag standing = GUI::GET::visibility(page, ::ASK);
  if (GUI::GET::clicked(page, ::DOOR)) return ::raised(page, !standing);
  if (VIEWS::chorded(VIEWS::SETTINGS::SUMMONED))
    return ::summoned(page, !standing);
  if (!standing) return;
  ::pressed(page);
  ::worded(page);
  VIEWS::MOTION::turned(page);
  VIEWS::TABS::turned(page);
  if (GUI::GET::clicked(page, ::CLOSE) || VIEWS::escaped())
    ::raised(page, false);
}
