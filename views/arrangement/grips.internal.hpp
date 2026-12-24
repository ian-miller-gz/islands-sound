// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/stroke.hpp>

#include "../../history.hpp"
#include "../../timeline.hpp"
#include "boxes.internal.hpp"

namespace SOUND::VIEWS::ARRANGEMENT {

void grips();

constexpr STRING::Hot MOVED = "move";
constexpr STRING::Hot SHAPED = "shape";

struct Claim {
  Whole row = NONE;
  Whole end = NONE;
};

struct Carry {
  Whole row = NONE;
  Box cut;
};

auto clip(const Box &cut, const Box &was)
  -> SOUND::ARRANGEMENT::TRACK::LANE::Clip;

auto trimmed(const Box &box, Integer by) -> Whole;

void relaid(Vector<Carry> moved);

auto lodged(
  STRING::Hot act, const String &said, const Vector<Placement> &landing,
  const Vector<Placement> &stood) -> Vector<Placement>;

void spanned(const Vector<Carry> &carried);

auto claimed(const GUI::SAC::STROKE::Gesture &gesture) -> Claim;

auto gripped(const GUI::SAC::STROKE::Gesture &gesture) -> Flag;

auto landing(
  const Claim &claim, const GUI::SAC::STROKE::Gesture &gesture, Flag settle)
  -> Box;

auto travelled(
  const Claim &claim, const GUI::SAC::STROKE::Gesture &gesture, Flag settle)
  -> Vector<Carry>;

auto crowded(const Vector<Carry> &carried) -> Flag;

auto walled(const Claim &claim, Whole landed) -> Whole;

}  // namespace SOUND::VIEWS::ARRANGEMENT
