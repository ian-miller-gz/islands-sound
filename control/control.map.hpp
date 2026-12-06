// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "control.hpp"

namespace SOUND::CONTROL::MAP {

using Binding = SOUND::Binding;

struct Turn {
  Address address;
  Float fraction = 0.0f;
};

struct Ear {
  String device;
  Whole channel = 0;
};

using Scope = auto (*)(const String &node) -> Vector<Ear>;

auto scope(Scope reader) -> Flag;

void arm(const Address &address);

void cancel();

auto listening() -> Address;

void disarm(const Address &address);

void assign(const Address &address, Whole number);

auto bound(const Address &address) -> Binding;

auto held() -> const Vector<Binding> &;

void adopt(const Vector<Binding> &bindings);

auto settle(const Vector<String> &gone) -> Vector<Binding>;

void give(const Vector<Binding> &bindings);

auto heard(const MIDI::Message &message, const String &device) -> Flag;

auto scaled(const AUDIO::PLUGIN::Control &control, Float fraction) -> Float;

auto stepped(const AUDIO::PLUGIN::Control &control, Float value) -> Float;

auto drained() -> Vector<Turn>;

}  // namespace SOUND::CONTROL::MAP

namespace SOUND::CONTROL::MAP::GET {

auto ears(const String &node) -> Vector<Ear>;

auto ear(const String &node) -> Ear;

}  // namespace SOUND::CONTROL::MAP::GET
