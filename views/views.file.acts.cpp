// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.file.acts.hpp"

#include "../commands.hpp"
#include "../text.hpp"
#include "views.ask.hpp"
#include "views.file.hpp"
#include "views.hotkeys.hpp"

namespace {
using namespace SOUND;
namespace FILE = VIEWS::FILE;

constexpr STRING::Hot HEAD = "ask.prune.head", NOTE = "ask.prune.note";
constexpr STRING::Hot REMOVES = "ask.prune.remove",
                      CANCELS = "ask.prune.cancel";

void fresh() { FILE::ask(FILE::FRESH); }
void renamed() { FILE::sheet(true); }
void quit() { FILE::ask(FILE::QUIT); }

void prune() {
  VIEWS::ASK::raise(
    FILE::PRUNE, {TEXT::get(::HEAD),
                  TEXT::fill(::NOTE, COMMANDS::unused()),
                  {::REMOVES, ::CANCELS},
                  true});
}

constexpr auto held(Whole letter, Flag shift = false) -> VIEWS::Chord {
  return {.code = letter, .control = true, .shift = shift};
}

constexpr FILE::Act ACTS[] = {
  {"menu.file.new", ::fresh, ::held('N'), "new session"},
  {"menu.file.open", FILE::shelve, ::held('O'), "open session"},
  {"menu.file.save", FILE::save, ::held('S'), "save"},
  {"menu.file.save-as", ::renamed, ::held('S', true), "save as"},
  {"menu.file.import", FILE::import},
  {"menu.file.found", FILE::SONG::found},
  {"menu.file.export", FILE::SONG::leave},
  {"menu.file.clean-up", ::prune},
  {"menu.file.quit", ::quit}};

[[maybe_unused]] const Flag listed =
  VIEWS::HOTKEYS::offer(VIEWS::HOTKEYS::FAMILY::SESSION, ::ACTS);

}  // namespace

auto SOUND::VIEWS::FILE::acts() -> std::span<const Act> { return ::ACTS; }
