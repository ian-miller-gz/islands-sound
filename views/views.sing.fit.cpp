// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <iterator>

#include "../score.hpp"
#include "views.sing.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot GRID = "sing.grid.{}";
constexpr STRING::Hot FREE = "sing.key.0", KEYED = "sing.key.1";
constexpr STRING::Hot KEYLESS = "sing.key.none";
constexpr STRING::Hot MARKED = "selected", PLAIN = "place";
constexpr Whole GRIDS[] = {0, PULSES, PULSES / 2, PULSES / 3, PULSES / 4};

Whole grid = 0;
Flag fitted = true;

void dressed(GUI::Handle page, const String &door, Flag on) {
  GUI::set(page, door.c_str(), GUI::Style{on ? ::MARKED : ::PLAIN});
}

}  // namespace

auto SOUND::VIEWS::SING::keyed(const MELODY::Place &place) -> Key {
  return SCORE::keyed(place.keys, SCORE::pulsed(place.at, place.tempos));
}

void SOUND::VIEWS::SING::chosen(GUI::Handle page, const Key &key) {
  for (Whole at = 0; at < std::size(::GRIDS); ++at) {
    const String door = std::format(::GRID, at);
    if (GUI::GET::clicked(page, door.c_str())) ::grid = ::GRIDS[at];
    ::dressed(page, door, ::grid == ::GRIDS[at]);
  }
  const Flag stands = !key.scale.empty();
  if (GUI::GET::clicked(page, ::FREE)) ::fitted = false;
  if (stands && GUI::GET::clicked(page, ::KEYED)) ::fitted = true;
  ::dressed(page, ::FREE, !fit(key).keyed);
  ::dressed(page, ::KEYED, fit(key).keyed);
  GUI::set(page, ::KEYED, GUI::Visibility{stands});
  GUI::set(page, ::KEYLESS, GUI::Visibility{!stands});
  if (stands) GUI::set(page, ::KEYED, GUI::Text{SCORE::named(key)});
}

auto SOUND::VIEWS::SING::fit(const Key &key) -> MELODY::Fit {
  return {.grid = ::grid, .keyed = ::fitted && !key.scale.empty()};
}
