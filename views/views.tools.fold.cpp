// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.glyphs.hpp"
#include "views.motion.hpp"
#include "views.tools.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::TOOLS::PALETTE;

constexpr STRING::Hot FOLD = "tools.fold";
constexpr STRING::Hot FACES[] = {VIEWS::GLYPH::UNFOLDED, VIEWS::GLYPH::FOLDED};

struct Crease {
  Float from = 0.0f, since = 0.0f;
  Flag folded = false, stood = false, moving = false;
};

VIEWS::WINDOWS::Each<Crease> creases;

void show(GUI::Handle page, STRING::Hot id, Flag on) {
  if (GUI::GET::visibility(page, id) != on)
    GUI::set(page, id, GUI::Visibility{on});
}

auto shut(GUI::Handle page) -> Float {
  if (!GUI::GET::visibility(page, PALETTE)) return 0.0f;
  return GUI::GET::extent(page, PALETTE).h;
}

void turned(GUI::Handle page) {
  ::Crease &held = ::creases();
  const Flag folded = VIEWS::TOOLS::GET::folded();
  if (folded == held.stood) return;
  held.from = ::shut(page);
  held.since = VIEWS::MOTION::now();
  held.stood = folded;
  held.moving = VIEWS::MOTION::on();
}

}  // namespace

void SOUND::VIEWS::TOOLS::bar(GUI::Handle page) {
  if (!gripped()) ::show(page, HANDLE, GET::docked() || String(set()) != BARE);
}

void SOUND::VIEWS::TOOLS::fold(Flag on) { ::creases().folded = on; }

void SOUND::VIEWS::TOOLS::press(GUI::Handle page) {
  const Flag loose = !GET::docked();
  ::show(page, ::FOLD, loose);
  if (loose && GUI::GET::clicked(page, ::FOLD)) fold(!GET::folded());
  const STRING::Hot face = ::FACES[GET::folded()];
  if (String(GUI::GET::text(page, ::FOLD)) != face)
    GUI::set(page, ::FOLD, GUI::Text{face});
}

auto SOUND::VIEWS::TOOLS::creased(GUI::Handle page, Float full) -> Flag {
  if (String(set()) == BARE) return false;
  ::turned(page);
  ::Crease &held = ::creases();
  const Float share = held.moving ? MOTION::gone(held.since) : 1.0f;
  held.moving = share < 1.0f;
  ::show(page, PALETTE, held.moving || !held.stood);
  if (!held.moving && !held.stood) return false;
  sized(
    page, MOTION::between(held.from, held.stood ? 0.0f : full, share), true);
  return true;
}

auto SOUND::VIEWS::TOOLS::GET::folded() -> Flag {
  return creased() && !docked();
}

auto SOUND::VIEWS::TOOLS::GET::creased() -> Flag { return ::creases().folded; }
