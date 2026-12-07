// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../session.hpp"
#include "../text.hpp"
#include "views.ask.hpp"
#include "views.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot ASK = "recovery.ask";
constexpr STRING::Hot NOTE = "recovery.note";
constexpr STRING::Hot TAKE = "recovery.take";
constexpr STRING::Hot DROP = "recovery.drop";
constexpr STRING::Hot FOUND = "recovery.note.found";

Flag hidden = false;
Whole offer = 0;
Whole mark = 0;

String unnamed;

auto note(GUI::Handle page) -> String {
  if (::unnamed.empty()) ::unnamed = GUI::GET::text(page, ::NOTE);
  const String &name = SESSION::held().name;
  return name.empty() ? ::unnamed : TEXT::fill(::FOUND, name);
}

auto shown() -> Flag {
  if (!COMMANDS::owed()) return false;
  if (::offer != COMMANDS::offers() || ::mark != COMMANDS::moved())
    ::hidden = false;
  ::offer = COMMANDS::offers();
  return !::hidden;
}

}  // namespace

auto SOUND::VIEWS::recovering() -> Flag {
  return COMMANDS::owed() && !::hidden;
}

void SOUND::VIEWS::recovery() {
  const GUI::Handle page = document();
  const Flag up = ::shown();
  GUI::set(page, ::ASK, GUI::Visibility{up});
  if (!up) return;
  GUI::set(page, ::NOTE, GUI::Text{::note(page)});
  if (GUI::GET::clicked(page, ::TAKE))
    return VIEWS::TOLD::say(COMMANDS::answer(true));
  if (GUI::GET::clicked(page, ::DROP))
    return VIEWS::TOLD::say(COMMANDS::answer(false));
  if (!VIEWS::escaped()) return;
  ::hidden = true;
  ::mark = COMMANDS::moved();
}
