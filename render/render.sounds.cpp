// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <limits>

#include "render.rails.hpp"

void SOUND::RENDER::STRUCK::counted(
  Rail::Notes &notes, Whole channel, Whole pitch, Flag struck) {
  Byte &strikes =
    notes.strikes[std::min(channel, Rail::Notes::ROWS - 1)][pitch];
  if (struck && strikes < std::numeric_limits<Byte>::max()) {
    ++strikes;
    ++notes.open;
  }
  if (!struck && strikes > 0) {
    --strikes;
    --notes.open;
  }
}

void SOUND::RENDER::STRUCK::sounded(
  const String &root, Whole out, const Vector<AUDIO::PLUGIN::Event> &events) {
  using AUDIO::PLUGIN::Event;
  if (events.empty()) return;
  Rail &held = rail(root, out);
  for (const Event &event : events)
    if (event.index < GRAPH::PITCHES && event.kind <= Event::NOTE_OFF)
      counted(
        held.sounds, event.channel, event.index, event.kind == Event::NOTE_ON);
}

void SOUND::RENDER::STRUCK::silenced(
  const String &root, Whole out, Vector<AUDIO::PLUGIN::Event> &into) {
  Rail &held = rail(root, out);
  std::ranges::fill(held.held, false);
  ended(
    held.sounds, [&](const AUDIO::PLUGIN::Event &off) { into.push_back(off); });
}
