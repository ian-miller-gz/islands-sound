// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../score.hpp"
#include "render.internal.hpp"

void SOUND::RENDER::stamped(
  Vector<AUDIO::PLUGIN::Event> &out, const Port &port) {
  for (AUDIO::PLUGIN::Event &event : out) {
    event.channel = port.channel;
    if (event.kind == AUDIO::PLUGIN::Event::NOTE_ON)
      event.value = SCORE::forced(port.force, event.value);
  }
}

auto SOUND::RENDER::GET::channel(
  const Vector<AUDIO::PLUGIN::Event> &events, Whole kept) -> Whole {
  Whole held = AUDIO::PLUGIN::Event::NONE;
  for (const AUDIO::PLUGIN::Event &event : events) {
    if (event.channel == AUDIO::PLUGIN::Event::NONE) continue;
    if (held != AUDIO::PLUGIN::Event::NONE && held != event.channel)
      return AUDIO::PLUGIN::Event::NONE;
    held = event.channel;
  }
  return held == AUDIO::PLUGIN::Event::NONE ? kept : held;
}

void SOUND::RENDER::inherited(
  Whole channel, Vector<AUDIO::PLUGIN::Event> &made) {
  for (AUDIO::PLUGIN::Event &event : made)
    if (event.channel == AUDIO::PLUGIN::Event::NONE) event.channel = channel;
}
