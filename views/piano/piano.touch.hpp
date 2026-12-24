// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/carry.hpp>

#include "piano.notes.hpp"

namespace SOUND::VIEWS::ROLL {

void walk(GUI::Handle page);

void grasped(GUI::Handle page);

void hands();

auto pluck(GUI::Handle page, Whole row) -> Flag;
void plucked(GUI::Handle page);

void keyed();

auto watched() -> GUI::SAC::CARRY::Watch;

void steadied(GUI::Handle page, Vector<Pip> &wanted, const Vector<Flag> &kept);

namespace SHED {
void hands();
}  // namespace SHED

namespace HANDS {
auto snapping() -> Whole;
}  // namespace HANDS

}  // namespace SOUND::VIEWS::ROLL
