// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <threads/shared.hpp>

#include "../journal.hpp"
#include "control.internal.hpp"
#include "control.missed.hpp"

namespace {
using namespace SOUND;

struct Intake {
  Whole lanes = CHANNELS, picked = 0;
  THREADS::Shared<Flag> muted{false};
};

Intake intake;
PACE::Line line;

String opened;

auto wide(const String &device) -> Whole {
  for (const AUDIO::INPUT::Device &row : CONTROL::inputs())
    if (row.name == device && row.channels != 0) return row.channels;
  return CHANNELS;
}

auto laid(const AUDIO::Sample *from, Whole frames) -> Whole {
  return JOURNAL::push(frames, [from](Whole channel, Whole frame) {
    const Whole lane = std::min(::intake.picked + channel, ::intake.lanes - 1);
    return Float(from[frame * ::intake.lanes + lane]) / SCALE;
  });
}

void pushed(const AUDIO::Sample *from, Whole frames, void *) {
  if (::intake.muted.load()) return;
  JOURNAL::streamed(CONTROL::missed(::line, JOURNAL::GET::stood() + frames));
  const Whole at = ::laid(from, frames);
  PACE::told(::line, PACE::instant(), at + frames);
  CONTROL::PROBE::taken(from, frames, ::intake.lanes, at);
}

void shut(CONTROL::Live &live) {
  AUDIO::INPUT::remove(live.stream);
  live.stream = AUDIO::INPUT::NONE;
  ::intake.lanes = CHANNELS;
  ::intake.picked = 0;
}

auto taken(const CONTROL::Live &live) -> String {
  return CONTROL::offered(live.input.device) ? live.input.device : String();
}

void hearken(CONTROL::Live &live) {
  ::opened = ::taken(live);
  const Whole wide = ::wide(::opened);
  const Whole channel = std::min(live.input.channel, wide - 1);
  const Whole first = channel - channel % AUDIO::LANES;
  ::intake.lanes = std::min(wide - first, AUDIO::LANES);
  ::intake.picked = channel - first;
  live.stream = AUDIO::INPUT::create(
    RATE, ::intake.lanes, ::opened, first, ::pushed, nullptr);
  if (live.stream == AUDIO::INPUT::NONE) ::shut(live);
}

}  // namespace

void SOUND::CONTROL::relisten() {
  Live &live = standing();
  if (live.stream == AUDIO::INPUT::NONE || ::taken(live) == ::opened) return;
  ::shut(live);
  ::hearken(live);
}

auto SOUND::CONTROL::intake() -> const PACE::Line & { return ::line; }

void SOUND::CONTROL::listen(Flag on) {
  Live &live = standing();
  if (on == live.listening) return;
  live.listening = on;
  if (!on) return live.stream == AUDIO::INPUT::NONE ? void() : ::shut(live);
  JOURNAL::stand();
  PACE::clear(::line);
  ::intake.muted.store(false);
  ::hearken(live);
}

auto SOUND::CONTROL::hear(const AUDIO::Sample *from, Whole frames) -> Whole {
  Live &live = standing();
  if (!live.taking || frames == 0) return 0;
  if (live.stream != AUDIO::INPUT::NONE) {
    ::shut(live);
    ::intake.muted.store(true);
    note({.kind = Entry::SHIFTED});
  }
  for (Whole at = 0; at < frames; at += GRAIN)
    ::laid(from + at * CHANNELS, std::min(GRAIN, frames - at));
  return frames;
}
