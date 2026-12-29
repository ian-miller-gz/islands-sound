// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/input.hpp>

#include "../commands.hpp"
#include "views.hotkeys.hpp"

namespace {
using namespace SOUND;

constexpr Whole UNDO = 'Z';
constexpr Whole REDO = 'Y';
constexpr Whole CASED = 'a' - 'A';

struct Journal {
  VIEWS::Chord chord;
  auto (*act)() -> String = nullptr;
  STRING::Hot name = "";
};

constexpr Journal JOURNALS[] = {
  {{.code = ::UNDO, .control = true}, COMMANDS::undo, "undo"},
  {{.code = ::UNDO, .control = true, .shift = true}, COMMANDS::redo, "redo"},
  {{.code = ::REDO, .control = true}, COMMANDS::redo, "redo"}};

[[maybe_unused]] const Flag listed =
  VIEWS::HOTKEYS::offer(VIEWS::HOTKEYS::FAMILY::SESSION, ::JOURNALS);

}  // namespace

auto SOUND::VIEWS::folded(Whole code) -> Whole {
  return code >= 'a' && code <= 'z' ? code - ::CASED : code;
}

auto SOUND::VIEWS::matched(const Chord &chord, const INPUT::KEYS::Event &key)
  -> Flag {
  const Flag shifted = key.shift && key.codepoint != INPUT::KEYS::TAB;
  return key.action == chord.action && folded(key.codepoint) == chord.code &&
         key.control == chord.control && shifted == chord.shift;
}

auto SOUND::VIEWS::undoing(const INPUT::KEYS::Event &key) -> Flag {
  return matched(::JOURNALS[0].chord, key);
}

auto SOUND::VIEWS::journaled(const INPUT::KEYS::Event &key) -> Flag {
  for (const ::Journal &row : ::JOURNALS)
    if (matched(row.chord, key)) return !row.act().empty();
  return false;
}
