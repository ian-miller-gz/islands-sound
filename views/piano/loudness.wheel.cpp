// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "piano.loudness.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace LOUDNESS = SOUND::VIEWS::ROLL::LOUDNESS;

constexpr Float STILL = 0.0f;

struct Turned {
  Whole row = NONE;
  Flag open = false;
  Whole turning = NONE;
};

VIEWS::Sided<Turned> turned;

void closed(Turned &run) {
  if (run.open) HISTORY::end();
  run.open = false;
}

void opened(Turned &run, Whole row) {
  if (run.open && run.turning != row) ::closed(run);
  if (!run.open) HISTORY::begin();
  run = {row, true, row};
}

auto over(GUI::Handle page) -> Flag {
  const String id = GUI::GET::hover(page);
  return id == LOUDNESS::STRIP || id.starts_with(LOUDNESS::STEMS) ||
         id.starts_with(LOUDNESS::HEADS);
}

auto above(GUI::Handle page) -> Flag {
  const GUI::Position spot = GUI::GET::spot(page);
  const GUI::Position at = GUI::GET::origin(page, LOUDNESS::STRIP);
  const GUI::Extent size = GUI::GET::measured(page, LOUDNESS::STRIP);
  return spot.x >= at.x && spot.x < at.x + size.w && spot.y >= at.y &&
         spot.y < at.y + size.h;
}

auto steps(const GUI::NGA::Wheel &turn) -> Float {
  const Whole notch = turn.control ? LOUDNESS::FINE : LOUDNESS::NOTCH;
  return turn.turns * Float(notch) / ROLL::FULL;
}

}  // namespace

void SOUND::VIEWS::ROLL::LOUDNESS::wheel(
  GUI::Handle page, const Vector<Stem> &stems) {
  Turned &run = ::turned();
  if (GUI::GET::pressed(page) || !::above(page)) ::closed(run);
  if (GUI::GET::pressed(page) || !::over(page)) run.row = NONE;
  const GUI::NGA::Wheel turn = GUI::NGA::GET::wheel(page, STRIP);
  if (turn.turns == ::STILL) return;
  const Stem *stem = grasped(page, stems, turn.across, turn.down);
  if (stem == nullptr) return;
  ::opened(run, stem->row);
  Hold hold;
  touch(page, hold, *stem);
  const Float moved = ::steps(turn);
  for (Touch &one : hold.touched) one.velocity = clamped(one.from + moved);
  wrote(hold);
}

auto SOUND::VIEWS::ROLL::LOUDNESS::GET::wheeled() -> Whole {
  return ::turned().row;
}

void SOUND::VIEWS::ROLL::LOUDNESS::rested() { ::closed(::turned()); }
