// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "control.internal.hpp"

namespace {
using namespace SOUND;
using CONTROL::Entry;
using CONTROL::Live;

auto tapped(const Live &live) -> Whole {
  if (!live.taking) return live.take.tapped;
  Whole longest = 0;
  for (const CONTROL::Seat &seat : live.take.seats)
    if (seat.source != NONE)
      longest = std::max(
        longest, JOURNAL::GET::frames(JOURNAL::Feed::MIX, seat.source));
  return longest;
}

}  // namespace

void SOUND::CONTROL::arm(Flag on) {
  Live &live = standing();
  if (on) JOURNAL::stand();
  live.armed = on;
  if (!on) live.early.clear();
}

auto SOUND::CONTROL::reel() -> Reel {
  const Live &live = standing();
  return {
    .armed = live.armed,
    .taking = live.taking,
    .closing = live.closing,
    .at = live.take.at,
    .frames = live.take.frames,
    .notes = live.take.notes.size(),
    .heard = live.taking ? JOURNAL::GET::frames(JOURNAL::Feed::DEVICE)
                         : live.take.heard,
    .tapped = ::tapped(live),
    .turned = Whole(
      std::ranges::count(live.take.turned, false, &CONTROL::Turned::lifted)),
    .dialled = live.take.dialled.size()};
}

auto SOUND::CONTROL::landed() -> Take & { return standing().take; }

void SOUND::CONTROL::note(const Entry &entry) {
  put(standing().take, entry);
  JOURNAL::post(TAKE::said(entry));
}
