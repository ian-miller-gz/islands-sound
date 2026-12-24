// SPDX-License-Identifier: AGPL-3.0-or-later
#include "piano.acts.hpp"
#include "piano.modes.hpp"
#include "systems/systems.hpp"

namespace {
using namespace SOUND;
namespace MODE = SOUND::VIEWS::ROLL::MODE;

struct Held {
  Whole mode = MODE::SELECT, before = MODE::SELECT;
};

VIEWS::WINDOWS::Each<Held> modes;

}  // namespace

auto SOUND::VIEWS::ROLL::MODE::held() -> Whole { return ::modes().mode; }

auto SOUND::VIEWS::ROLL::MODE::editing() -> Flag { return held() == EDIT; }

void SOUND::VIEWS::ROLL::MODE::take(Whole mode) {
  ::Held &now = ::modes();
  if (mode == now.mode) return;
  if (mode != SELECT) dropped(document());
  if (now.mode != EDIT) now.before = now.mode;
  now.mode = mode;
  MENU::lower();
}

void SOUND::VIEWS::ROLL::MODE::leave() { take(::modes().before); }
