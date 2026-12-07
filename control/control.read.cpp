// SPDX-License-Identifier: AGPL-3.0-or-later
#include "control.internal.hpp"
#include "control.map.hpp"

namespace {
using namespace SOUND;

constexpr Whole ROOM = 64;

auto noted(const MIDI::Message &message) -> Flag {
  return message.kind == MIDI::Message::NOTE_ON ||
         message.kind == MIDI::Message::NOTE_OFF;
}

auto turned(
  CONTROL::Live &live, const MIDI::Message &message, const String &device)
  -> Flag {
  if (live.taking)
    live.take.dialled.push_back(
      {.number = message.first,
       .at = CONTROL::reached(live),
       .value = Float(message.second) / Float(CONTROL::LOUDEST)});
  return CONTROL::MAP::heard(message, device) || CONTROL::pedal(message);
}

auto struck(CONTROL::Live &live, const MIDI::Message &message) -> Flag {
  const Flag on = message.kind == MIDI::Message::NOTE_ON && message.second > 0;
  const AUDIO::PLUGIN::Event edge = {
    .kind = on ? AUDIO::PLUGIN::Event::NOTE_ON : AUDIO::PLUGIN::Event::NOTE_OFF,
    .offset = 0,
    .index = message.first,
    .value = on ? Float(message.second) / Float(CONTROL::LOUDEST) : 0.0f};
  if (CONTROL::hold(edge)) return true;
  live.arrived.push_back({edge, CONTROL::arrival(message)});
  CONTROL::capture(edge);
  return true;
}

}  // namespace

auto SOUND::CONTROL::arrival(const MIDI::Message &message) -> Whole {
  return message.arrived == MIDI::UNSTAMPED ? NONE : message.arrived;
}

auto SOUND::CONTROL::read() -> Whole {
  static Vector<MIDI::Message> wire(::ROOM);
  const Whole count = MIDI::read(wire);
  Whole folded = 0;
  for (Whole at = 0; at < count; ++at)
    if (read(wire[at], MIDI::GET::named(wire[at].port))) ++folded;
  return folded;
}

auto SOUND::CONTROL::read(const MIDI::Message &message) -> Flag {
  return read(message, String());
}

auto SOUND::CONTROL::read(const MIDI::Message &message, const String &device)
  -> Flag {
  Live &live = standing();
  if (!device.empty()) live.heard.push_back({device, message});
  if (message.kind == MIDI::Message::CONTROL)
    return ::turned(live, message, device);
  if (!::noted(message)) return false;
  if (live.track == NONE && !device.empty()) return false;
  const Whole before = live.arrived.size();
  const Flag took = ::struck(live, message);
  if (!device.empty() && live.arrived.size() > before)
    live.heard.back().edge = live.arrived.size() - 1;
  return took;
}
