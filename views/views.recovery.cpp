// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../session.hpp"
#include "../text.hpp"
#include "views.ask.hpp"
#include "views.hpp"
#include "views.plates.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot ASK = "recovery.ask";
constexpr STRING::Hot NOTE = "recovery.note";
constexpr STRING::Hot TAKE = "recovery.take";
constexpr STRING::Hot DROP = "recovery.drop";
constexpr STRING::Hot FOUND = "recovery.note.found";
constexpr STRING::Hot LEFT = "recovery.note.left";
constexpr STRING::Hot SEVERAL = "recovery.note.several";
constexpr STRING::Hot KEPT = "told.recovery.kept";

Whole hidden = 0;

auto note() -> String {
  const Vector<String> &keys = COMMANDS::OWED::keys();
  if (keys.size() > 1)
    return TEXT::fill(::SEVERAL, keys.size(), SESSION::parted(keys.front()));
  const String &name = SESSION::held().name;
  return name.empty() ? TEXT::get(::LEFT) : TEXT::fill(::FOUND, name);
}

void answered(Flag take) { VIEWS::TOLD::say(COMMANDS::answer(take).notice); }

}  // namespace

auto SOUND::VIEWS::recovering() -> Flag {
  return COMMANDS::owed() && ::hidden != COMMANDS::offers();
}

void SOUND::VIEWS::recovery() {
  const GUI::Handle page = document();
  const Flag up = recovering();
  GUI::set(page, ::ASK, GUI::Visibility{up});
  if (!up) return;
  GUI::set(page, ::NOTE, GUI::Text{::note()});
  if (GUI::GET::clicked(page, ::TAKE)) return ::answered(true);
  if (GUI::GET::clicked(page, ::DROP)) return ::answered(false);
  if (ASK::busy() || !VIEWS::escaped()) return;
  ::hidden = COMMANDS::offers();
  TOLD::say(TEXT::get(::KEPT));
}
