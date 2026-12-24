// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "views.raised.hpp"
#include "views.tools.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot LINE = "palette {} {} at {:g} {:g}{} {}";
constexpr STRING::Hot HELD = " held";
constexpr STRING::Hot LOOSE = "";
constexpr STRING::Hot DOCKED = "docked";
constexpr STRING::Hot LOOSELY[] = {"floating", "folded"};

auto stands(GUI::Handle page) -> GUI::Position {
  using namespace SOUND::VIEWS::TOOLS;
  if (GET::docked() || gripped()) return GUI::GET::origin(page, HANDLE);
  const GUI::Position to = GET::stand();
  return {window(page).w - plate(page).w + to.x, to.y};
}

auto manner() -> STRING::Hot {
  using namespace SOUND::VIEWS::TOOLS;
  return GET::docked() ? ::DOCKED : ::LOOSELY[GET::folded()];
}

void said(SHELL::Session &session) {
  const GUI::Handle page = VIEWS::TOOLS::page();
  const GUI::Position at = ::stands(page);
  const Flag held = VIEWS::RAISED::up() || VIEWS::TOOLS::over();
  session.print(
    std::format(
      ::LINE, VIEWS::SPLIT::REGIONS[VIEWS::SPLIT::focused()],
      VIEWS::TOOLS::set(), at.x, at.y, held ? ::HELD : ::LOOSE, ::manner()));
}

}  // namespace

void SOUND::VIEWS::TOOLS::state(SHELL::Session &session) {
  for (Whole window = 0; window < WINDOWS::COUNT; ++window) {
    if (window != WINDOWS::HOME && !WINDOWS::standing()) continue;
    const WINDOWS::Stand stand(window);
    ::said(session);
  }
}
