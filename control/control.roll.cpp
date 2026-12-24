// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "control.internal.hpp"

namespace {
using namespace SOUND;
using CONTROL::Clock;
using CONTROL::Entry;
using CONTROL::Live;

constexpr Whole EARLY = 150'000'000;

void begin(Live &live, const Clock &clock) {
  const Whole at =
    live.rolling ? clock.position : std::min(clock.origin, clock.position);
  const Whole lead = clock.position - at;
  live.taking = true;
  live.take = {
    .seats = live.seats,
    .at = at,
    .frames = lead,
    .lead = lead,
    .passes = {{0, at}}};
  JOURNAL::open(
    {.session = live.session,
     .at = at,
     .lead = lead,
     .head = CONTROL::TAKE::headed(live.take)});
  const Whole now = CONTROL::instant();
  for (const CONTROL::Early &one : live.early)
    if (now - one.arrived <= ::EARLY + lead * CONTROL::SECOND / RATE)
      CONTROL::note(one.entry);
  live.early.clear();
  live.settled = NONE;
  CONTROL::aligned(live);
}

void finish(Live &live) {
  CONTROL::lifted();
  CONTROL::sealed(live.take);
  live.take.heard = CONTROL::reel().heard;
  live.take.tapped = CONTROL::reel().tapped;
  live.taking = false;
  live.closing = live.gathering = true;
  live.ended = CONTROL::instant();
  live.brought = live.voiced && live.stream != AUDIO::INPUT::NONE;
}

}  // namespace

auto SOUND::CONTROL::tend(const Clock &clock) -> Flag {
  Live &live = standing();
  live.tended = clock.voiced ? clock.instant : instant();
  live.lag = clock.voiced ? Integer(clock.lag) + live.offset : 0;
  if (live.taking) clocked(live, clock);
  live.position = clock.position;
  live.wraps = clock.wraps;
  live.voiced = clock.voiced;
  if (live.taking) rested();
  if (live.taking && clock.rolling) aligned(live);
  const Flag running = live.armed && clock.rolling && !live.parted;
  if (live.taking && !running) ::finish(live);
  live.parted = false;
  if (live.closing) {
    if (!closed(live)) return false;
    live.rolling = clock.rolling;
    return true;
  }
  if (running && !live.taking) ::begin(live, clock);
  live.rolling = clock.rolling;
  return false;
}

void SOUND::CONTROL::part() {
  Live &live = standing();
  if (!live.taking && !live.closing) return;
  live.touches.clear();
  live.taking = live.closing = live.gathering = false;
  live.take = {};
  JOURNAL::part();
}
