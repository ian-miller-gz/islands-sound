// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "signals.internal.hpp"

namespace SOUND::VIEWS::SIGNALS {

struct Shift {
  Integer at = 0;
  Float value = 0.0f;
};

struct Fall {
  Whole stock = NONE, index = NONE, at = 0, local = 0;
  Float value = 0.0f;
  Whole shape = SHAPE::HOLD;
  Float bend = 0.0f;
};

auto shifted(const GUI::SAC::CARRY::Drop &hand, const Point &held) -> Shift;

auto fallen(
  const Vector<GUI::SAC::CARRY::Drop> &drops, const Point &held, Whole leader,
  const Shift &shift) -> Vector<Fall>;

auto fallen(const Vector<Whole> &rows, const Shift &shift) -> Vector<Fall>;

void land(const Vector<Fall> &falls, STRING::Hot act);

void nudge(GUI::Handle page, const Shift &shift);

}  // namespace SOUND::VIEWS::SIGNALS
