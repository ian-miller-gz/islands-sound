// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../views.quantize.hpp"
#include "../views.tools.hpp"
#include "../views.warp.hpp"
#include "ruler.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot TOGGLE = "arrangement.snap";
constexpr STRING::Hot MARKED = "selected";
constexpr STRING::Hot PLAIN = "icon";

VIEWS::WINDOWS::Each<Flag> standing{true};

auto grid() -> COMMANDS::Grid {
  if (!::standing()) return {};
  return {
    .pulses = VIEWS::ARRANGEMENT::step(),
    .frames = VIEWS::ARRANGEMENT::rung().span};
}

[[maybe_unused]] const Flag stated = VIEWS::GRID::state(::grid);

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::gridded() -> Flag { return ::standing(); }

auto SOUND::VIEWS::ARRANGEMENT::snapping() -> Flag {
  return ::standing() && !GUI::GET::chorded(VIEWS::document()).alt;
}

auto SOUND::VIEWS::ARRANGEMENT::runged(Whole at) -> Whole {
  if (const Whole pulses = step(); pulses != 0)
    return WARP::snapped(at, pulses);
  const Whole span = rung().span;
  return span == 0 ? at : (at + span / 2) / span * span;
}

auto SOUND::VIEWS::ARRANGEMENT::floored(Whole at) -> Whole {
  if (const Whole pulses = step(); pulses != 0)
    return WARP::floored(at, pulses);
  const Whole span = rung().span;
  return span == 0 ? at : at / span * span;
}

auto SOUND::VIEWS::ARRANGEMENT::ceiled(Whole at) -> Whole {
  if (const Whole pulses = step(); pulses != 0) return WARP::ceiled(at, pulses);
  const Whole span = rung().span;
  return span == 0 ? at : (at + span - 1) / span * span;
}

void SOUND::VIEWS::ARRANGEMENT::snap() {
  if (!TOOLS::serves()) return;
  const GUI::Handle page = TOOLS::page();
  if (GUI::GET::clicked(page, ::TOGGLE)) ::standing() = !::standing();
  GUI::set(page, ::TOGGLE, GUI::Style{::standing() ? ::MARKED : ::PLAIN});
}

void SOUND::VIEWS::ARRANGEMENT::snap(SHELL::Session &session) {
  session.print(std::format("snap {}", ::standing() ? "on" : "off"));
}
