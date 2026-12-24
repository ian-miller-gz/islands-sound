// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../history.hpp"

namespace SOUND::COMMANDS::CHANGE {

auto relays(const Change &change) -> Flag;
auto laid(const Change &change, Flag shelved = false) -> Vector<Placement>;
auto relaid(Vector<Placement> laid, Flag shelved = false) -> Vector<Placement>;

struct Carry {
  Vector<Tempo> stood;
  Vector<ARRANGEMENT::TRACK::LANE::Clip> rulers;
};

auto carrying(const Change &change) -> Carry;

void carried(const Carry &carry, Flag written);

}  // namespace SOUND::COMMANDS::CHANGE
