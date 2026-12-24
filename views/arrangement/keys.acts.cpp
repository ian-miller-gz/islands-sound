// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/input.hpp>

#include "../views.hotkeys.hpp"
#include "acts.internal.hpp"
#include "arrangement.opened.hpp"
#include "choice.internal.hpp"
#include "keys.internal.hpp"
#include "outtakes.hpp"
#include "stroke.internal.hpp"

namespace {
using namespace SOUND;
namespace KEYS = INPUT::KEYS;
namespace ARRANGEMENT = SOUND::VIEWS::ARRANGEMENT;
namespace HOTKEYS = SOUND::VIEWS::HOTKEYS;

constexpr Whole COPY = 'C';
constexpr Whole PASTE = 'V';
constexpr Whole CUT = 'X';
constexpr Whole DRAW = 'D';
constexpr Whole PICK = 'S';
constexpr Whole OPEN = 'E';
constexpr Whole SPLIT = 'P';
constexpr Whole RENAME = 'R';
constexpr Whole ALL = 'A';
constexpr STRING::Hot NUDGE = "nudge";

void axed(GUI::Handle) {
  if (!ARRANGEMENT::OUTTAKES::shed())
    ARRANGEMENT::lifted(ARRANGEMENT::chosen());
}

void edit(GUI::Handle page) {
  VIEWS::ARRANGEMENT::opened(page, VIEWS::ARRANGEMENT::picked(page));
}

void draw(GUI::Handle) { VIEWS::ARRANGEMENT::drawn(true); }

void pick(GUI::Handle) { VIEWS::ARRANGEMENT::drawn(false); }

struct Act {
  KEYS::Action action = KEYS::TEXT;
  Whole letter = 0;
  Flag control = false, shift = false;
  void (*act)(GUI::Handle page) = nullptr;
  STRING::Hot name = "";
};

constexpr Act ACTS[] = {
  {.action = KEYS::DELETE, .act = ::axed, .name = "delete"},
  {.action = KEYS::ERASE, .act = ::axed, .name = "delete"},
  {.letter = ::COPY, .control = true, .act = ARRANGEMENT::copy, .name = "copy"},
  {.letter = ::PASTE,
   .control = true,
   .act = ARRANGEMENT::paste,
   .name = "paste"},
  {.letter = ::CUT, .control = true, .act = ARRANGEMENT::cut, .name = "cut"},
  {.letter = ::DRAW,
   .control = true,
   .act = ARRANGEMENT::duplicate,
   .name = "duplicate"},
  {.letter = ::DRAW, .act = ::draw, .name = "draw"},
  {.letter = ::PICK, .act = ::pick, .name = "select"},
  {.letter = ::OPEN, .control = true, .act = ::edit, .name = "edit"},
  {.letter = ::SPLIT, .act = ARRANGEMENT::divide, .name = "split"},
  {.letter = ::RENAME,
   .control = true,
   .act = ARRANGEMENT::rename,
   .name = "rename"},
  {.letter = ::ALL, .control = true, .act = ARRANGEMENT::all, .name = "all"},
  {.letter = KEYS::ESCAPE, .act = ARRANGEMENT::none, .name = "cancel"},
  {.action = KEYS::RIGHT, .act = ARRANGEMENT::later, .name = ::NUDGE},
  {.action = KEYS::LEFT, .act = ARRANGEMENT::earlier, .name = ::NUDGE},
  {.action = KEYS::RIGHT,
   .shift = true,
   .act = ARRANGEMENT::after,
   .name = ::NUDGE},
  {.action = KEYS::LEFT,
   .shift = true,
   .act = ARRANGEMENT::before,
   .name = ::NUDGE},
};

[[maybe_unused]] const Flag listed =
  HOTKEYS::offer(HOTKEYS::FAMILY::ARRANGEMENT, ::ACTS);

auto matched(const Act &act, const KEYS::Event &key) -> Flag {
  if (act.action != key.action) return false;
  if (act.control != key.control || act.shift != key.shift) return false;
  if (act.action != KEYS::TEXT) return true;
  return act.letter == VIEWS::folded(key.codepoint);
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::acted(GUI::Handle page, const KEYS::Event &key)
  -> Flag {
  for (const ::Act &act : ::ACTS) {
    if (!::matched(act, key)) continue;
    act.act(page);
    return true;
  }
  return false;
}
