// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.motion.hpp"
#include "views.tools.internal.hpp"

namespace {
using namespace SOUND;

struct Change {
  Vector<String> stood;
  Float from = 0.0f, since = 0.0f;
  Whole born = 0;
  Flag known = false, moving = false, opened = false;
};

VIEWS::WINDOWS::Each<Change> changes;

auto near(GUI::Handle page, Float deep) -> Flag {
  const GUI::Position spot = GUI::GET::spot(page);
  const GUI::Position home = GUI::GET::origin(page, VIEWS::TOOLS::PALETTE);
  const Float wide = GUI::GET::extent(page, VIEWS::TOOLS::PALETTE).w;
  return spot.x >= home.x && spot.x < home.x + wide && spot.y >= home.y &&
         spot.y < home.y + deep;
}

void began(GUI::Handle page, const Vector<String> &now) {
  ::Change &held = ::changes();
  const Flag first = VIEWS::reborn(held.born) || !held.known;
  if (!first && held.stood == now) return;
  const Flag starts = !first && !held.moving && !held.stood.empty();
  if (starts && VIEWS::MOTION::on()) {
    held.from = GUI::GET::extent(page, VIEWS::TOOLS::PALETTE).h;
    held.moving = true;
    held.opened = false;
    held.since = 0.0f;
    VIEWS::TOOLS::ghost(page, held.stood);
  }
  if (first) held.moving = false;
  held.stood = now;
  held.known = true;
}

auto spent() -> Float {
  ::Change &held = ::changes();
  if (!held.moving) return 1.0f;
  if (held.opened && held.since <= 0.0f) held.since = VIEWS::MOTION::now();
  const Float share = held.opened ? VIEWS::MOTION::gone(held.since) : 0.0f;
  held.opened = true;
  held.moving = share < 1.0f;
  return share;
}

}  // namespace

void SOUND::VIEWS::TOOLS::sized(GUI::Handle page, Float deep, Flag clipped) {
  const GUI::Extent size = GUI::GET::extent(page, PALETTE);
  if (size.h != deep) GUI::set(page, PALETTE, GUI::Extent{size.w, deep});
  if (GUI::GET::clipping(page, PALETTE) != clipped)
    GUI::set(page, PALETTE, GUI::Clipping{clipped});
}

void SOUND::VIEWS::TOOLS::settle() {
  const GUI::Handle page = TOOLS::page();
  if (page == GUI::NONE) return;
  lay(page);
  bar(page);
  ::Change &held = ::changes();
  if (creased(page, deep(page)) || !GUI::GET::visibility(page, PALETTE)) {
    held.moving = false;
    fade(page, 1.0f);
    return held.stood.clear();
  }
  ::began(page, standing(page));
  const Float share = ::spent();
  const Float full = deep(page);
  const Flag whole = !held.moving || ::near(page, full);
  if (whole) held.from = full;
  sized(page, whole ? full : MOTION::between(held.from, full, share), !whole);
  fade(page, share);
}
