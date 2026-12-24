// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/graphics/windows.hpp>

#include "views.internal.hpp"
#include "views.overlay.hpp"
#include "views.raised.hpp"
#include "views.split.regions.hpp"
#include "views.windows.hpp"

namespace {
using namespace SOUND;
namespace WINDOWS = SOUND::VIEWS::WINDOWS;

Whole fore = WINDOWS::HOME;
Flag focused = false;
Flag regional = false;

auto pressed(Whole window) -> Flag {
  const WINDOWS::Stand stand(window);
  if (VIEWS::sheet() == GUI::NONE) return false;
  const GUI::Handle twin = VIEWS::SPLIT::second();
  return GUI::GET::pressed(VIEWS::sheet()) ||
         (twin != GUI::NONE && GUI::GET::pressed(twin));
}

auto away() -> Whole {
  const WINDOWS::Stand stand(WINDOWS::AWAY);
  return WINDOWS::number();
}

}  // namespace

auto SOUND::VIEWS::WINDOWS::fronted() -> Whole {
  return standing() ? ::fore : HOME;
}

void SOUND::VIEWS::WINDOWS::front(Whole window) {
  ::fore = window < COUNT ? window : HOME;
}

void SOUND::VIEWS::WINDOWS::fronting() {
  const Flag away = standing() && GFX::WINDOWS::GET::focused(::away());
  if (away != ::focused) front(away ? AWAY : HOME);
  ::focused = away;
  for (Whole window = 0; window < COUNT; ++window)
    if (::pressed(window)) front(window);
}

auto SOUND::VIEWS::WINDOWS::claimant() -> GUI::Handle {
  const GUI::Handle twin = SPLIT::second();
  const Flag below = SPLIT::focused() == SPLIT::BELOW &&
                     SPLIT::lower() != NONE && twin != GUI::NONE;
  const Flag above = !String(GUI::GET::editing(sheet())).empty() ||
                     RAISED::up() || RAISED::listed(sheet());
  return below && !above ? twin : sheet();
}

auto SOUND::VIEWS::WINDOWS::unclaimed() -> INPUT::KEYS::Event {
  if (OVERLAY::get().handed()) return OVERLAY::get().unclaimed();
  const Stand stand(fronted());
  const GUI::Handle twin = SPLIT::second();
  const INPUT::KEYS::Event above = GUI::GET::keyed(sheet());
  const INPUT::KEYS::Event below =
    twin == GUI::NONE ? INPUT::KEYS::Event{} : GUI::GET::keyed(twin);
  const Flag none = above.action == INPUT::KEYS::TEXT && above.codepoint == 0;
  return none ? below : above;
}

void SOUND::VIEWS::WINDOWS::keyed() {
  const Stand stand(fronted());
  const OVERLAY::Overlay &over = OVERLAY::get();
  GUI::focus(over.handed() ? over.panel() : claimant(), true);
  RAISED::hold();
}

SOUND::VIEWS::WINDOWS::Regional::Regional() : before(::regional) {
  ::regional = true;
}

SOUND::VIEWS::WINDOWS::Regional::~Regional() { ::regional = before; }

auto SOUND::VIEWS::WINDOWS::hushed() -> Flag {
  return ::regional && current() != fronted();
}
