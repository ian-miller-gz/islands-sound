// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.controls.hpp"
#include "../views.tools.internal.hpp"
#include "piano.modes.hpp"

namespace {
using namespace SOUND;
using VIEWS::SPLIT::BELOW;

constexpr STRING::Hot MAIN = "main", NOTES = "piano";
constexpr Float LIFT = 12.0f;

auto papered(Whole region) -> Flag {
  const VIEWS::SPLIT::Turn turn(region == BELOW);
  return VIEWS::ROLL::papered();
}

}  // namespace

auto SOUND::VIEWS::TOOLS::sunk(GUI::Handle page, GUI::Position at)
  -> GUI::Position {
  if (String(set()) != ::NOTES) return at;
  const Whole region = SPLIT::focused();
  if (!::papered(region)) return at;
  const Float top = region == BELOW ? SPLIT::top() : 0.0f;
  const Float foot =
    GUI::GET::origin(page, ::MAIN).y + top + SPLIT::depth(region);
  return {at.x, foot - plate(page).h - ::LIFT};
}
