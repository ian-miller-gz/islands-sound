// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "control.hpp"
#include "control.heard.hpp"
#include "control.map.hpp"
#include "control.script.hpp"

namespace SOUND::CONTROL {

struct Live {
  Whole track = NONE, lane = NONE;
  String aim;
  Vector<AUDIO::PLUGIN::Event> arrived;
  Vector<Heard> heard;
  Map<String, Whole> routed;
  Whole position = 0;
  Whole wraps = 0;
  Whole elapsed = 0;
  Flag armed = false, taking = false, ready = false;
  Take take;
  Whole opened[PITCHES] = {};
  Flag holding[PITCHES] = {};
  Float force[PITCHES] = {};
  Whole stream = AUDIO::INPUT::NONE;
  Vector<AUDIO::Sample> scratch;
  Input input;
  Whole lanes = CHANNELS;
  Whole picked = 0;
  Flag sustained = false;
  Vector<AUDIO::PLUGIN::Event> deferred;
};

auto standing() -> Live &;

auto values() -> Vector<Value> &;

auto rests() -> Vector<Value> &;

auto reached(const Live &live) -> Whole;

void clocked(Live &live, const Clock &clock);

void capture(const AUDIO::PLUGIN::Event &edge);

void listening(Flag on);

auto pedal(const MIDI::Message &message) -> Flag;

auto hold(const AUDIO::PLUGIN::Event &edge) -> Flag;

void lift();

void shift(const String &node);

}  // namespace SOUND::CONTROL

namespace SOUND::CONTROL::MAP {

auto learned() -> Vector<Binding> &;

void forget();

}  // namespace SOUND::CONTROL::MAP
