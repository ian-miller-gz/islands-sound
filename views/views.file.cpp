// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../text.hpp"
#include "views.ask.hpp"
#include "views.file.acts.hpp"
#include "views.file.hpp"
#include "views.files.hpp"
#include "views.hpp"
#include "views.plates.hpp"

namespace {
using namespace SOUND;
namespace FILE = VIEWS::FILE;

constexpr STRING::Hot DOOR = "file";
constexpr STRING::Hot FILED = "file";

Flag raised = false;

void raise() {
  Vector<STRING::Hot> keys;
  for (const FILE::Act &act : FILE::acts()) keys.push_back(act.key);
  VIEWS::MENU::raise(TEXT::GET::strings(keys), ::FILED, ::DOOR);
  VIEWS::MENU::tips(VIEWS::TOOLTIPS::filled(keys));
}

void took() {
  if (VIEWS::ASK::taken(FILE::PRUNE) == 0)
    VIEWS::TOLD::say(COMMANDS::prune().notice);
  if (!::raised) return;
  const Whole row = VIEWS::MENU::taken(::FILED);
  if (!VIEWS::MENU::standing()) ::raised = false;
  if (row != NONE) FILE::acts()[row].act();
}

void keyed() {
  for (const FILE::Act &act : FILE::acts())
    if (act.name[0] != '\0' && VIEWS::chorded(act.chord)) return act.act();
}

}  // namespace

void SOUND::VIEWS::file() {
  const GUI::Handle page = document();
  ASK::frame();
  TOLD::frame();
  FILE::named();
  FILE::guard(FILE::asked());
  FILE::shelf();
  FILES::frame();
  FILE::imported();
  FILE::SONG::frame();
  ::took();
  ::keyed();
  if (!GUI::GET::clicked(page, ::DOOR)) return;
  if (::raised) {
    VIEWS::MENU::lower();
    ::raised = false;
    return;
  }
  ::raise();
  ::raised = true;
}
