// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "lane.internal.hpp"

void SOUND::VIEWS::LANE::returned(GUI::Handle page, Face &one) {
  if (one.entry.zoom.value <= UNSEEN || scoped(one) != NONE) return;
  const String id = field();
  GUI::NGA::set(page, id.c_str(), GUI::NGA::Bounds{});
  GUI::NGA::set(page, id.c_str(), one.entry.zoom);
  GUI::NGA::set(page, id.c_str(), one.entry.pan);
  one.pan = one.entry.pan;
  one.zoom = one.entry.zoom;
  one.entry = {};
}
