// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.tools.internal.hpp"

namespace {
using namespace SOUND;

constexpr Whole UNSEEN = 0;
constexpr STRING::Hot PLATES[] = {
  "graph.browse", "graph.catalog", "lane.mapping", "lane.numbers"};

VIEWS::WINDOWS::Each<Flag> grip;

auto inside(GUI::Handle page, STRING::Hot id, GUI::Position spot) -> Flag {
  if (!GUI::GET::visibility(page, id)) return false;
  const GUI::Position at = GUI::GET::origin(page, id);
  const GUI::Extent size = GUI::GET::measured(page, id);
  return size.w > ::UNSEEN && spot.x >= at.x && spot.x < at.x + size.w &&
         spot.y >= at.y && spot.y < at.y + size.h;
}

}  // namespace

auto SOUND::VIEWS::TOOLS::gripped() -> Flag {
  const GUI::Handle page = TOOLS::page();
  if (page == GUI::NONE || !GUI::GET::held(page)) ::grip() = false;
  if (page == GUI::NONE) return false;
  for (const GUI::Event &event : GUI::GET::events(page))
    if (event.kind == GUI::Event::PRESSED && String(event.id) == HANDLE)
      ::grip() = GUI::GET::held(page);
  return ::grip();
}

auto SOUND::VIEWS::TOOLS::over() -> Flag {
  const GUI::Handle page = TOOLS::page();
  if (page == GUI::NONE) return false;
  const GUI::Position spot = GUI::GET::spot(page);
  if (gripped() || ::inside(page, HANDLE, spot)) return true;
  if (::inside(page, PALETTE, spot)) return true;
  for (STRING::Hot plate : ::PLATES)
    if (::inside(page, plate, spot)) return true;
  return false;
}
