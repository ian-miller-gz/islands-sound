// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "views.split.regions.hpp"
#include "views.tools.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot LINE = "palette {} {} at {:g} {:g}{} {}";
constexpr STRING::Hot HELD = " held";
constexpr STRING::Hot LOOSE = "";
constexpr STRING::Hot STANDS[] = {"floating", "docked"};

void said(SHELL::Session &session) {
  const GUI::Handle page = VIEWS::TOOLS::page();
  const GUI::Position at = GUI::GET::origin(page, VIEWS::TOOLS::HANDLE);
  const Flag held = page != GUI::NONE && GUI::GET::claimed() == page;
  session.print(
    std::format(
      ::LINE, VIEWS::SPLIT::REGIONS[VIEWS::SPLIT::focused()],
      VIEWS::TOOLS::set(), at.x, at.y, held ? ::HELD : ::LOOSE,
      ::STANDS[VIEWS::TOOLS::GET::docked()]));
}

}  // namespace

void SOUND::VIEWS::TOOLS::state(SHELL::Session &session) {
  for (Whole window = 0; window < WINDOWS::COUNT; ++window) {
    if (window != WINDOWS::HOME && !WINDOWS::standing()) continue;
    const WINDOWS::Stand stand(window);
    ::said(session);
  }
}
