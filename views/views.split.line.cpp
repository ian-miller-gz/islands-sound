// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.internal.hpp"
#include "views.split.internal.hpp"
#include "views.weights.hpp"

namespace {
using namespace SOUND;

constexpr Float HALVES = 2.0f;

}  // namespace

void SOUND::VIEWS::SPLIT::lined(GUI::Handle page) {
  const Float pixel = WEIGHTS::whole(SHUT);
  if (pixel <= SHUT) return;
  const Float top = GUI::GET::origin(page, BAR).y;
  const Float middle = top + GUI::GET::extent(page, BAR).h / ::HALVES;
  const Float row = WEIGHTS::snapped(middle - pixel / ::HALVES) - top;
  const GUI::Position at = GUI::GET::position(page, LINE);
  const GUI::Extent size = GUI::GET::extent(page, LINE);
  if (at.y != row) GUI::set(page, LINE, GUI::Position{at.x, row});
  const Float hair = WEIGHTS::hair();
  if (size.h != hair) GUI::set(page, LINE, GUI::Extent{size.w, hair});
}
