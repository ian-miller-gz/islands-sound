// SPDX-License-Identifier: AGPL-3.0-or-later
#include "control.internal.hpp"

void SOUND::CONTROL::reseat(Whole track, Flag stands) {
  Live &live = standing();
  if (live.track == NONE) return;
  if (stands) {
    if (live.track >= track) live.track += 1;
    return;
  }
  if (live.track == track) return drive(NONE);
  if (live.track > track) live.track -= 1;
}

void SOUND::CONTROL::reseat(Whole track, Whole lane, Flag stands) {
  Live &live = standing();
  if (live.track != track || live.lane == NONE) return;
  if (stands) {
    if (live.lane >= lane) live.lane += 1;
    return;
  }
  if (live.lane > lane) return void(live.lane -= 1);
  if (live.lane != lane) return;
  live.lane = NONE;
  arm(false);
}

void SOUND::CONTROL::carry(Whole from, Whole to) {
  Live &live = standing();
  if (live.track == NONE) return;
  if (live.track == from)
    live.track = to;
  else if (from < live.track && live.track <= to)
    live.track -= 1;
  else if (to <= live.track && live.track < from)
    live.track += 1;
}
