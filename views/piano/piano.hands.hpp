// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/carry.hpp>

#include "piano.internal.hpp"

namespace SOUND::VIEWS::ROLL::HANDS {

struct Shift {
  Integer at = 0;
  Integer rows = 0;
};

struct Hold {
  Whole row = NONE;
  Pip pip;
  Integer crossing = 0;
};

struct Stroke {
  GUI::Position from, to;
  String target;
  Flag opened = false, standing = false, lifted = false;
};

void sense(GUI::Handle page);

auto crossed() -> Flag;

void grab(GUI::Handle page);

void release();

void drop(GUI::Handle page);

void pull(GUI::Handle page, Whole row, const Pip &pip);

auto grown(GUI::Handle page, Whole row, const Pip &pip) -> Integer;

auto carried(const Hold &hold, Whole row, Pip &pip) -> Flag;

auto shift(
  const Vector<GUI::SAC::CARRY::Drop> &landings, const Hold &hold,
  const GUI::SAC::CARRY::Drop &hand) -> Shift;

void lift(Vector<Pip> &wanted);

void followed(GUI::Handle page, const Vector<Pip> &wanted);

void spanned(GUI::Handle page);

void span(SHELL::Session &session);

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

auto resting(const Pip &pip) -> GUI::Position;

void grip(GUI::Handle page, const Vector<Pip> &drawn);

void erased(GUI::Handle page);

auto kept(GUI::Handle page, const Vector<Pip> &was, const Vector<Pip> &wanted)
  -> Vector<Flag>;
void restated(GUI::Handle page, const Vector<Flag> &marks);

auto strayed(GUI::Handle page, Whole row, GUI::Position at) -> Flag;

}  // namespace SOUND::VIEWS::ROLL::HANDS

namespace SOUND::VIEWS::ROLL::HANDS::GET {

auto stroke() -> const Stroke &;

auto hold() -> const Hold &;

}  // namespace SOUND::VIEWS::ROLL::HANDS::GET
