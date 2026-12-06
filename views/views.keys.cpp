// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include <island/input.hpp>

#include "../commands.hpp"
#include "../graph.hpp"
#include "views.hotkeys.hpp"
#include "views.internal.hpp"

namespace {
using namespace SOUND;

constexpr Whole UNDO = 'Z';
constexpr Whole REDO = 'Y';
constexpr Whole CASED = 'a' - 'A';
constexpr Whole BLANK = ' ';

INPUT::KEYS::Event held;
Flag drained = false;
Flag spent = false;
Flag deaf = false;
Flag hot = false;

auto matched(const VIEWS::Chord &chord, const INPUT::KEYS::Event &key) -> Flag {
  return key.action == chord.action &&
         VIEWS::folded(key.codepoint) == chord.code &&
         key.control == chord.control && key.shift == chord.shift;
}

auto real(const VIEWS::Chord &chord) -> Flag {
  if (chord.action != INPUT::KEYS::HOTKEY || chord.control || chord.shift)
    return false;
  const Flag keyed = ::held.action == INPUT::KEYS::HOTKEY;
  if (::hot || (keyed && ::held.codepoint == chord.code)) return false;
  return INPUT::GET::pressed(INPUT::KEYS::FUNCTION + chord.code);
}

auto noted(const INPUT::KEYS::Event &key) -> Flag {
  if (key.action != INPUT::KEYS::TEXT || key.control || key.alt) return false;
  if (key.codepoint <= ::BLANK || VIEWS::spelling()) return false;
  return GRAPH::listening();
}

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

auto SOUND::VIEWS::journaled(const INPUT::KEYS::Event &key) -> Flag {
  for (const ::Journal &row : ::JOURNALS)
    if (::matched(row.chord, key)) return !row.act().empty();
  return false;
}

auto SOUND::VIEWS::chorded(const Chord &chord) -> Flag {
  if (::deaf || WINDOWS::hushed() || ::noted(::held)) return false;
  if (::real(chord)) {
    ::hot = true;
    return true;
  }
  if (::drained || !::matched(chord, ::held)) return false;
  ::drained = true;
  ::spent = true;
  return true;
}

void SOUND::VIEWS::polled() {
  GUI::poll();
  ::held = WINDOWS::unclaimed();
  ::drained = false;
  ::spent = false;
  ::deaf = false;
  ::hot = false;
  latched(::held);
}

auto SOUND::VIEWS::struck() -> INPUT::KEYS::Event {
  if (::deaf || WINDOWS::hushed() || ::noted(::held)) return {};
  if (std::exchange(::drained, true)) return {};
  return ::held;
}

void SOUND::VIEWS::listen(Flag on) { ::deaf = !on; }

auto SOUND::VIEWS::listening() -> Flag { return !::deaf; }

auto SOUND::VIEWS::escaped() -> Flag {
  if (::deaf || ::held.action != INPUT::KEYS::TEXT) return false;
  if (::held.codepoint != INPUT::KEYS::ESCAPE || WINDOWS::hushed())
    return false;
  if (lasted()) return false;
  return !std::exchange(::spent, true);
}
