// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.internal.hpp"
#include "views.split.regions.hpp"

namespace {
using namespace SOUND;

auto owned(GUI::Handle page, const String &door, STRING::Hot panel) -> Flag {
  for (const GUI::Event &event : GUI::GET::events(page)) {
    if (event.kind != GUI::Event::PRESSED) continue;
    const String id(event.id);
    if (!door.empty() && (id == door || id.starts_with(door + ".")))
      return true;
    if (id.starts_with(panel)) return true;
  }
  return false;
}

}  // namespace

auto SOUND::VIEWS::elsewhere(STRING::Hot door, STRING::Hot panel) -> Flag {
  if (VIEWS::escaped()) return true;
  const GUI::Handle pages[] = {SPLIT::home(), SPLIT::second()};
  Flag pressed = false;
  for (const GUI::Handle page : pages) {
    if (page == GUI::NONE || !GUI::GET::pressed(page)) continue;
    if (::owned(page, String(door), panel)) return false;
    pressed = true;
  }
  return pressed;
}
