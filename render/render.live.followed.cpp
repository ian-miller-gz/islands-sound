// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "render.live.hpp"

namespace {
using namespace SOUND;

constexpr Whole KEYS = 256;

MIDI::Message keys[KEYS];
Whole count = 0;

auto found(const MIDI::Message &message) -> MIDI::Message * {
  return std::find_if(::keys, ::keys + ::count, [&](const MIDI::Message &key) {
    return key.port == message.port && key.channel == message.channel &&
           key.first == message.first;
  });
}

}  // namespace

void SOUND::RENDER::LIVE::followed(const MIDI::Message &message, Whole kind) {
  MIDI::Message *key = ::found(message);
  const Flag stands = key != ::keys + ::count;
  if (kind == AUDIO::PLUGIN::Event::NOTE_OFF && stands)
    *key = ::keys[--::count];
  if (kind == AUDIO::PLUGIN::Event::NOTE_ON && !stands && ::count < KEYS)
    ::keys[::count++] = message;
}

void SOUND::RENDER::LIVE::ended(
  const GRAPH::ROUTES::Table &table, Whole frames) {
  raised(table, MIDI::UNSTAMPED, frames);
  while (::count != 0) {
    MIDI::Message lift = ::keys[--::count];
    lift.arrived = MIDI::UNSTAMPED;
    route(table, lift, AUDIO::PLUGIN::Event::NOTE_OFF, frames);
  }
}
