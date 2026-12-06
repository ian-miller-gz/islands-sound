// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/carry.hpp>

#include "piano.internal.hpp"

namespace SOUND::VIEWS::ROLL::HANDS {

struct Shift {
  Integer at = 0;
  Integer rows = 0;
};

auto settled(Whole pulses) -> Whole;

auto snapping() -> Whole;

auto travelled(Float units) -> Integer;

auto walled(const Vector<Pip> &pips, Integer by) -> Integer;

auto bounded(const Pip &pip, Whole length) -> Whole;

void fenced(const Pip &leader, const Vector<Pip> &mates, GUI::Walls &walls);

auto held() -> Pip;

auto shifted(const Pip &pip, const GUI::SAC::CARRY::Drop &landing) -> Shift;

auto moved(Whole at, Integer by) -> Whole;

auto raised(const Pip &pip, Integer by, Whole at) -> Whole;

auto handle(Whole row) -> String;

auto resting(Whole length) -> Float;

void grip(GUI::Handle page, const Vector<Pip> &drawn);

void erased(GUI::Handle page);

auto kept(
  GUI::Handle page, const Vector<Pip> &was, const Vector<Pip> &wanted)
  -> Vector<Flag>;
void restated(GUI::Handle page, const Vector<Flag> &marks);

auto strayed(GUI::Handle page, Whole row, GUI::Position at) -> Flag;

}  // namespace SOUND::VIEWS::ROLL::HANDS
