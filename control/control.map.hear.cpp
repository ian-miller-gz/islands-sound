// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "control.internal.hpp"

namespace {
using namespace SOUND;
using CONTROL::MAP::Binding;

Vector<CONTROL::MAP::Turn> turns;

auto admits(Whole channel, const MIDI::Message &message) -> Flag {
  return channel == NONE || channel == message.channel;
}

auto reaches(
  const MIDI::Message &message, const String &device,
  const String &node) -> Flag {
  if (device.empty()) return true;
  return std::ranges::any_of(
    CONTROL::MAP::GET::ears(node), [&](const CONTROL::MAP::Ear &ear) {
      return ear.device == device && ::admits(ear.channel, message);
    });
}

auto matches(
  const Binding &binding, const MIDI::Message &message,
  const String &device) -> Flag {
  return binding.number == message.first &&
         ::admits(binding.channel, message) &&
         (binding.device.empty() || binding.device == device) &&
         ::reaches(message, device, binding.address.node);
}

void bind(const MIDI::Message &message, const String &device) {
  const Address listen = CONTROL::MAP::listening();
  CONTROL::MAP::disarm(listen);
  CONTROL::MAP::learned().push_back(
    {.address = listen,
     .number = message.first,
     .channel = message.channel,
     .device = device});
}

}  // namespace

auto SOUND::CONTROL::MAP::heard(
  const MIDI::Message &message, const String &device) -> Flag {
  const Address listen = listening();
  if (!listen.node.empty()) {
    if (!::reaches(message, device, listen.node)) return false;
    ::bind(message, device);
    return true;
  }
  Flag turned = false;
  for (const Binding &binding : learned())
    if (::matches(binding, message, device)) {
      ::turns.push_back(
        {.address = binding.address,
         .fraction = Float(message.second) / Float(LOUDEST)});
      turned = true;
    }
  return turned;
}

auto SOUND::CONTROL::MAP::drained() -> Vector<Turn> {
  Vector<Turn> handed;
  handed.swap(::turns);
  return handed;
}
