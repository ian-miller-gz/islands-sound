// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/input.hpp>

#include "../views.hotkeys.hpp"
#include "piano.acts.hpp"
#include "piano.internal.hpp"
#include "piano.loose.hpp"
#include "piano.touch.hpp"

namespace {
using namespace SOUND::VIEWS::ROLL;
namespace KEYS = INPUT::KEYS;
namespace HOTKEYS = SOUND::VIEWS::HOTKEYS;

constexpr Whole COPY = 'C';
constexpr Whole CUT = 'X';
constexpr Whole PASTE = 'V';
constexpr Whole DRAW = 'D';
constexpr Whole PICK = 'S';
constexpr Whole ALL = 'A';
constexpr Whole SNAP = 'Q';
constexpr Whole EDITS = 'E';
constexpr Whole ENDS = 'W';
constexpr Whole INVERT = 'I';
constexpr Whole REVERSE = 'B';
constexpr Whole LOUD = 'V';
constexpr Integer FORTH = 1;
constexpr Integer BACK = -1;
constexpr STRING::Hot NUDGE = "nudge";
constexpr STRING::Hot DELETES = "delete";

template <Whole mode>
void take(GUI::Handle) {
  MODE::take(mode);
}

void escape(GUI::Handle page) {
  if (!SOUND::VIEWS::escaped()) return;
  if (MODE::editing()) return MODE::leave();
  dropped(page);
}

template <Step step>
void nudge(GUI::Handle page) {
  moved(page, step);
}

constexpr auto RAISE = ::nudge<Step{.rows = ::FORTH}>;
constexpr auto LOWER = ::nudge<Step{.rows = ::BACK}>;
constexpr auto ABOVE = ::nudge<Step{.octaves = ::FORTH}>;
constexpr auto BELOW = ::nudge<Step{.octaves = ::BACK}>;
constexpr auto LATER = ::nudge<Step{.grains = ::FORTH}>;
constexpr auto EARLIER = ::nudge<Step{.grains = ::BACK}>;
constexpr auto AFTER = ::nudge<Step{.bars = ::FORTH}>;
constexpr auto BEFORE = ::nudge<Step{.bars = ::BACK}>;

constexpr Act ACTS[] = {
  {.letter = ::COPY, .control = true, .act = copy, .name = "copy"},
  {.letter = ::CUT, .control = true, .act = cut, .name = "cut"},
  {.letter = ::PASTE, .control = true, .act = paste, .name = "paste"},
  {.letter = ::ALL, .control = true, .act = all, .name = "all"},
  {.letter = ::DRAW, .act = ::take<MODE::DRAW>, .name = "draw", .every = true},
  {.letter = ::PICK,
   .act = ::take<MODE::SELECT>,
   .name = "select",
   .every = true},
  {.letter = ::EDITS, .act = ::take<MODE::EDIT>, .name = "edit", .every = true},
  {.action = KEYS::DELETE, .act = plucked, .name = ::DELETES},
  {.action = KEYS::ERASE, .act = plucked, .name = ::DELETES},
  {.letter = KEYS::ESCAPE, .act = ::escape, .name = "cancel", .every = true},
  {.action = KEYS::ENTER, .act = anchor, .name = "place"},
  {.action = KEYS::UP, .act = ::RAISE, .name = ::NUDGE},
  {.action = KEYS::DOWN, .act = ::LOWER, .name = ::NUDGE},
  {.action = KEYS::UP, .shift = true, .act = ::ABOVE, .name = ::NUDGE},
  {.action = KEYS::DOWN, .shift = true, .act = ::BELOW, .name = ::NUDGE},
  {.action = KEYS::RIGHT, .act = ::LATER, .name = ::NUDGE},
  {.action = KEYS::LEFT, .act = ::EARLIER, .name = ::NUDGE},
  {.action = KEYS::RIGHT, .shift = true, .act = ::AFTER, .name = ::NUDGE},
  {.action = KEYS::LEFT, .shift = true, .act = ::BEFORE, .name = ::NUDGE},
  {.letter = ::DRAW, .control = true, .act = doubled, .name = "duplicate"},
  {.letter = ::SNAP, .act = quantized, .name = "quantize"},
  {.letter = ::ENDS, .act = ended, .name = "quantize ends"},
  {.letter = ::INVERT, .act = inverted, .name = "invert"},
  {.letter = ::REVERSE, .act = reversed, .name = "reverse"},
  {.letter = ::LOUD, .act = loud, .name = "velocity"},
};

[[maybe_unused]] const Flag listed =
  HOTKEYS::offer(HOTKEYS::FAMILY::ROLL, ::ACTS);

}  // namespace

auto SOUND::VIEWS::ROLL::acts() -> std::span<const Act> { return ::ACTS; }
