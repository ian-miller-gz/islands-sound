// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../commands.hpp"
#include "../text.hpp"
#include "views.ask.hpp"
#include "views.file.hpp"
#include "views.hpp"

namespace {
using namespace SOUND;
namespace FILE = VIEWS::FILE;

constexpr STRING::Hot ASK = "file.ask";
constexpr STRING::Hot NAME = "file.name";
constexpr STRING::Hot NOTE = "file.note";
constexpr STRING::Hot KEEP = "file.keep";
constexpr STRING::Hot CANCEL = "file.cancel";
constexpr STRING::Hot REPLACE = "file.replace";
constexpr STRING::Hot STALE = "file.note.stale";
constexpr STRING::Hot HEAD = "ask.file.replace.head";
constexpr STRING::Hot DOORS[] = {
  "ask.file.replace.replace", "ask.file.replace.cancel"};

Flag up = false;
Flag fresh = false;
String pending;

void seat(GUI::Handle page, const String &note) {
  GUI::set(page, ::NOTE, GUI::Text{note});
  GUI::edit(page, ::NAME);
}

void opened(GUI::Handle page) {
  const String name = SESSION::held().name;
  GUI::set(page, ::NAME, GUI::Text{name});
  ::seat(page, SESSION::stale(name) ? TEXT::get(::STALE) : String());
  GUI::set(page, ::NAME, GUI::Caret{name.size(), 0});
}

auto landed(GUI::Handle page, const String &name) -> Flag {
  const COMMANDS::Answer told = COMMANDS::save(name);
  VIEWS::TOLD::say(told.notice);
  if (!told.done) return ::seat(page, told.notice), false;
  FILE::sheet(false);
  return true;
}

auto kept(GUI::Handle page) -> Flag {
  const String name = FILE::trimmed(GUI::GET::text(page, ::NAME));
  const COMMANDS::Answer fit = COMMANDS::unfit(name);
  if (!fit.done) return ::seat(page, fit.notice), false;
  const Flag own = name == SESSION::held().name;
  if (!SESSION::exists(name) || (own && !SESSION::stale(name)))
    return ::landed(page, name);
  ::pending = name;
  VIEWS::ASK::raise(
    ::REPLACE, {TEXT::get(::HEAD), name, {::DOORS[0], ::DOORS[1]}, true});
  return false;
}

}  // namespace

void SOUND::VIEWS::FILE::sheet(Flag on) {
  if (::up && !on && String(GUI::GET::editing(document())) == ::NAME)
    GUI::edit(document(), "");
  ::up = ::fresh = on;
}

auto SOUND::VIEWS::FILE::sheeted() -> Flag { return ::up; }

void SOUND::VIEWS::FILE::save() {
  const String name = SESSION::held().name;
  if (name.empty() || SESSION::stale(name)) return sheet(true);
  TOLD::say(COMMANDS::save(name).notice);
}

auto SOUND::VIEWS::FILE::asked() -> Flag {
  const GUI::Handle page = document();
  GUI::set(page, ::ASK, GUI::Visibility{::up});
  if (!::up) return false;
  if (std::exchange(::fresh, false)) ::opened(page);
  const Whole door = VIEWS::ASK::taken(::REPLACE);
  if (door == 0) return ::landed(page, ::pending);
  if (door != NONE) ::seat(page, String());
  if (VIEWS::ASK::busy()) return false;
  if (GUI::GET::committed(page, ::NAME) || GUI::GET::clicked(page, ::KEEP))
    return ::kept(page);
  if (GUI::GET::clicked(page, ::CANCEL) || VIEWS::escaped()) sheet(false);
  return false;
}
