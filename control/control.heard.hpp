// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "control.hpp"

namespace SOUND::CONTROL {

struct Heard {
  String device;
  MIDI::Message message;
  Whole edge = NONE;
  Flag mapped = false;
};

struct Struck {
  AUDIO::PLUGIN::Event edge;
  Whole arrived = NONE;
};

auto arrival(const MIDI::Message &message) -> Whole;
auto arrived() -> const Vector<Struck> &;

auto read(const MIDI::Message &message, const String &device) -> Flag;
auto heard() -> const Vector<Heard> &;
void strike(Whole seat, const Struck &struck);
void lift(const Struck &struck);
void dial(Whole seat, const Heard &heard);

void route(const String &node);
auto routed(const String &node) -> Whole;

}  // namespace SOUND::CONTROL
