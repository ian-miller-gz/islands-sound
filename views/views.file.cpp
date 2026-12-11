// SPDX-License-Identifier: AGPL-3.0-or-later
#include <ranges>

#include "../commands.hpp"
#include "../text.hpp"
#include "views.ask.hpp"
#include "views.file.hpp"
#include "views.hotkeys.hpp"
#include "views.internal.hpp"

namespace {
using namespace SOUND;
namespace FILE = VIEWS::FILE;

constexpr STRING::Hot DOOR = "file";
constexpr STRING::Hot FILED = "file";

constexpr STRING::Hot ROWS[] = {"menu.file.new",      "menu.file.open",
                                "menu.file.save",     "menu.file.save-as",
                                "menu.file.clean-up", "menu.file.quit"};
constexpr STRING::Hot PRUNE = "file.prune";
constexpr STRING::Hot HEAD = "ask.prune.head", NOTE = "ask.prune.note";
constexpr STRING::Hot REMOVES = "ask.prune.remove",
                      CANCELS = "ask.prune.cancel";

struct Key {
  VIEWS::Chord chord;
  Whole row = 0;
  STRING::Hot name = "";
};

constexpr Key KEYS[] = {
  {{.code = 'N', .control = true}, 0, "new session"},
  {{.code = 'O', .control = true}, 1, "open session"},
  {{.code = 'S', .control = true}, 2, "save"},
  {{.code = 'S', .control = true, .shift = true}, 3, "save as"}};

[[maybe_unused]] const Flag listed =
  VIEWS::HOTKEYS::offer(VIEWS::HOTKEYS::FAMILY::SESSION, ::KEYS);

Flag raised = false;

void mained(Whole row) {
  if (row == 0) return FILE::ask(FILE::FRESH);
  if (row == 1) return FILE::shelve();
  if (row == 2) return FILE::save();
  if (row == 3) return FILE::sheet(true);
  if (row == 5) return FILE::ask(FILE::QUIT);
  VIEWS::ASK::raise(
    ::PRUNE, {TEXT::get(::HEAD),
              TEXT::fill(::NOTE, COMMANDS::unused()),
              {::REMOVES, ::CANCELS},
              true});
}

void took() {
  if (VIEWS::ASK::taken(::PRUNE) == 0) VIEWS::TOLD::say(COMMANDS::prune());
  if (!::raised) return;
  const Whole row = VIEWS::MENU::taken(::FILED);
  if (!VIEWS::MENU::standing()) ::raised = false;
  if (row != NONE) ::mained(row);
}

void keyed() {
  for (const ::Key &key : ::KEYS)
    if (VIEWS::chorded(key.chord)) return ::mained(key.row);
}

}  // namespace

void SOUND::VIEWS::file() {
  const GUI::Handle page = document();
  ASK::frame();
  TOLD::frame();
  FILE::named();
  FILE::guard(FILE::asked());
  FILE::shelf();
  ::took();
  ::keyed();
  if (!GUI::GET::clicked(page, ::DOOR)) return;
  if (::raised) {
    VIEWS::MENU::lower();
    ::raised = false;
    return;
  }
  VIEWS::MENU::raise(
    TEXT::GET::strings(::ROWS),
    ::FILED, ::DOOR);
  VIEWS::MENU::tips(VIEWS::TOOLTIPS::filled(::ROWS));
  ::raised = true;
}
