// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/nga.hpp>

#include "arrangement.internal.hpp"
#include "bands.internal.hpp"

namespace {
using namespace SOUND;

Whole wanted = NONE;

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::reveal(Whole track) { ::wanted = track; }

void SOUND::VIEWS::ARRANGEMENT::revealed() {
  if (::wanted == NONE) return;
  const Vector<Ribbon> runs = ribbons();
  const auto run = std::ranges::find(runs, ::wanted, &Ribbon::track);
  if (run == runs.end()) return;
  ::wanted = NONE;
  const GUI::Handle page = document();
  const String id = board();
  const GUI::NGA::Pan held = GUI::NGA::GET::pan(page, id.c_str());
  const Float seen = GUI::GET::measured(page, id.c_str()).h;
  const Float least = std::min(run->top, run->bottom - seen);
  const Float down = std::clamp(held.y, least, run->top);
  if (down != held.y)
    GUI::NGA::set(page, id.c_str(), GUI::NGA::Pan{held.x, down});
}
