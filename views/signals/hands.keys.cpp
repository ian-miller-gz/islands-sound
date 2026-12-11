// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/input.hpp>

#include "../views.hotkeys.hpp"
#include "signals.land.hpp"

namespace {
using namespace SOUND;
using INPUT::KEYS::Action;
namespace HOTKEYS = SOUND::VIEWS::HOTKEYS;

constexpr Whole DRAW = 'D';
constexpr Whole PICK = 'S';
constexpr Integer FORTH = 1;
constexpr Integer BACK = -1;
constexpr Float NOTCH = 1.0f;
constexpr STRING::Hot NUDGE = "nudge";
constexpr STRING::Hot DELETES = "delete";

struct Key {
  Action action = INPUT::KEYS::TEXT;
  Whole letter = 0;
  Flag control = false;
  Flag shift = false;
  void (*act)(GUI::Handle page) = nullptr;
  STRING::Hot name = "";
};

struct Way {
  Integer across = 0, up = 0;
};

void erased(GUI::Handle page) {
  VIEWS::SIGNALS::erase(page, VIEWS::SIGNALS::chosen());
}

void draw(GUI::Handle) { VIEWS::SIGNALS::drawn(true); }

void pick(GUI::Handle) { VIEWS::SIGNALS::drawn(false); }

template <Way way>
void nudged(GUI::Handle page) {
  const Integer grain = Integer(VIEWS::SIGNALS::grain());
  VIEWS::SIGNALS::nudge(page, {way.across * grain, Float(way.up) * ::NOTCH});
}

constexpr auto LATER = ::nudged<Way{.across = ::FORTH}>;
constexpr auto EARLIER = ::nudged<Way{.across = ::BACK}>;
constexpr auto HIGHER = ::nudged<Way{.up = ::FORTH}>;
constexpr auto LOWER = ::nudged<Way{.up = ::BACK}>;

constexpr Key KEYS[] = {
  {.letter = ::DRAW, .act = ::draw, .name = "draw"},
  {.letter = ::PICK, .act = ::pick, .name = "select"},
  {.action = INPUT::KEYS::DELETE, .act = ::erased, .name = ::DELETES},
  {.action = INPUT::KEYS::ERASE, .act = ::erased, .name = ::DELETES},
  {.action = INPUT::KEYS::RIGHT,
   .shift = true,
   .act = ::LATER,
   .name = ::NUDGE},
  {.action = INPUT::KEYS::LEFT,
   .shift = true,
   .act = ::EARLIER,
   .name = ::NUDGE},
  {.action = INPUT::KEYS::UP, .shift = true, .act = ::HIGHER, .name = ::NUDGE},
  {.action = INPUT::KEYS::DOWN, .shift = true, .act = ::LOWER, .name = ::NUDGE},
};

[[maybe_unused]] const Flag listed =
  HOTKEYS::offer(HOTKEYS::FAMILY::CURVE, ::KEYS);

auto matched(const Key &row, const INPUT::KEYS::Event &key) -> Flag {
  if (row.action != key.action) return false;
  if (row.control != key.control || row.shift != key.shift) return false;
  if (row.action != INPUT::KEYS::TEXT) return true;
  return row.letter == VIEWS::folded(key.codepoint);
}

}  // namespace

void SOUND::VIEWS::SIGNALS::keyed() {
  const GUI::Handle page = document();
  const INPUT::KEYS::Event key = VIEWS::struck();
  if (VIEWS::journaled(key) || orphaned()) return;
  for (const ::Key &row : ::KEYS)
    if (::matched(row, key)) return row.act(page);
}
