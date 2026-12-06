// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "control.internal.hpp"

namespace {
using namespace SOUND;

void seal(CONTROL::Live &live, Whole pitch) {
  if (!live.holding[pitch]) return;
  live.holding[pitch] = false;
  const Whole from = live.opened[pitch];
  const Whole stands = CONTROL::reached(live);
  live.take.notes.push_back(
    {.pitch = pitch,
     .at = from,
     .length = stands > from ? stands - from : 0,
     .velocity = live.force[pitch]});
}

void begin(CONTROL::Live &live, const CONTROL::Clock &clock) {
  const Whole at = std::min(clock.origin, clock.position);
  live.taking = true;
  live.take = {.at = at, .passes = {{0, at}}, .lead = clock.position - at};
  live.elapsed = live.take.lead;
  for (Whole pitch = 0; pitch < CONTROL::PITCHES; ++pitch)
    live.holding[pitch] = false;
}

auto crossed(const CONTROL::Take &take) -> Whole {
  Whole longest = 0;
  for (const CONTROL::Crossed &held : take.tapped)
    if (!held.lanes.empty() && longest < held.lanes[0].size())
      longest = held.lanes[0].size();
  return longest;
}

auto lanes(const CONTROL::Take &take) -> Vector<Whole> {
  Vector<Whole> crossed;
  for (const CONTROL::Crossed &held : take.tapped)
    if (std::ranges::find(crossed, held.lane) == crossed.end())
      crossed.push_back(held.lane);
  return crossed;
}

void finish(CONTROL::Live &live) {
  for (Whole pitch = 0; pitch < CONTROL::PITCHES; ++pitch) ::seal(live, pitch);
  live.take.frames = CONTROL::reached(live);
  live.taking = false;
  live.ready = true;
}

}  // namespace

auto SOUND::CONTROL::reached(const Live &live) -> Whole {
  return live.elapsed;
}

void SOUND::CONTROL::capture(const AUDIO::PLUGIN::Event &edge) {
  Live &live = standing();
  if (!live.taking || edge.index >= PITCHES) return;
  ::seal(live, edge.index);
  if (edge.kind != AUDIO::PLUGIN::Event::NOTE_ON) return;
  live.holding[edge.index] = true;
  live.opened[edge.index] = reached(live);
  live.force[edge.index] = edge.value;
}

void SOUND::CONTROL::arm(Flag on) {
  standing().armed = on;
  listening(on);
}

auto SOUND::CONTROL::reel() -> Reel {
  const Live &live = standing();
  return {
    .armed = live.armed,
    .taking = live.taking,
    .at = live.take.at,
    .frames = live.taking ? reached(live) : live.take.frames,
    .notes = live.take.notes.size(),
    .heard = live.take.heard.empty() ? 0 : live.take.heard[0].size(),
    .tapped = ::crossed(live.take),
    .turned = live.take.turned.size(),
    .dialled = live.take.dialled.size(),
    .crossed = ::lanes(live.take)};
}

auto SOUND::CONTROL::tend(const Clock &clock) -> Flag {
  Live &live = standing();
  if (live.taking) clocked(live, clock);
  live.position = clock.position;
  live.wraps = clock.wraps;
  const Flag running = live.armed && clock.rolling;
  if (running && !live.taking) ::begin(live, clock);
  if (live.taking && !running) ::finish(live);
  const Flag closed = live.ready;
  live.ready = false;
  return closed;
}

auto SOUND::CONTROL::landed() -> const Take & { return standing().take; }
