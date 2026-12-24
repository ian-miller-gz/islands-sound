// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "control.hpp"
#include "../pace.hpp"
#include "control.heard.hpp"
#include "control.map.hpp"
#include "control.probe.hpp"
#include "control.script.hpp"

namespace SOUND::CONTROL {

constexpr Whole SECOND = 1'000'000'000;

struct Early {
  Entry entry;
  Whole arrived = 0;
};

struct Touch {
  Address address;
  Vector<Value> prior;
  Float before = 0.0f;
  Whole stamp = 0;
  Hand hand = Hand::RESTS;
};

struct Live {
  Whole track = NONE, lane = NONE;
  Vector<Arm> arms;
  String session;
  Vector<Seat> seats;
  String aim;
  Vector<Struck> arrived;
  Vector<Heard> heard;
  Map<String, Whole> routed;
  Whole position = 0;
  Whole wraps = 0;
  Whole tended = 0;
  Flag armed = false, taking = false, closing = false, parted = false;
  Flag gathering = false;
  Flag rolling = false, voiced = false, gripped = false, listening = false;
  Flag brought = false;
  Integer lag = 0, offset = 0;
  Whole settled = NONE, ended = 0;
  Take take;
  Vector<Early> early;
  Vector<Touch> touches;
  Vector<Loosed> loosed;
  Whole stream = AUDIO::INPUT::NONE;
  Input input;
  Flag sustained = false;
  Vector<AUDIO::PLUGIN::Event> deferred;
};

auto standing() -> Live &;

auto values() -> Vector<Value> &;

auto found(Vector<Value> &rows, const Address &address) -> Value *;

auto rests() -> Vector<Value> &;

auto instant() -> Whole;

auto reached(const Live &live, Whole arrived) -> Whole;

void aligned(Live &live);

auto closed(Live &live) -> Flag;

void note(const Entry &entry);

void rested();
void lifted();

void clocked(Live &live, const Clock &clock);

auto pedal(const MIDI::Message &message) -> Flag;

auto hold(const AUDIO::PLUGIN::Event &edge) -> Flag;

void lift();

void shift(const String &node);

}  // namespace SOUND::CONTROL

namespace SOUND::CONTROL::MAP {

auto learned() -> Vector<Binding> &;

void forget();

}  // namespace SOUND::CONTROL::MAP
