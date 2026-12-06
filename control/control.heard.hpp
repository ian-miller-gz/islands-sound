// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "control.hpp"

namespace SOUND::CONTROL {

struct Heard {
  String device;
  MIDI::Message message;
  Whole edge = NONE;
};

auto read(const MIDI::Message &message, const String &device) -> Flag;
auto heard() -> const Vector<Heard> &;
void route(const String &node);
auto routed(const String &node) -> Whole;

}  // namespace SOUND::CONTROL
