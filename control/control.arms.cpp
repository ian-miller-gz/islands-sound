// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "control.internal.hpp"

void SOUND::CONTROL::drive(Whole track) { drive(track, NONE); }

void SOUND::CONTROL::drive(Whole track, Whole lane) {
  drive(
    track == NONE ? Vector<Arm>()
                  : Vector<Arm>{{.track = track, .lane = lane}});
}

void SOUND::CONTROL::drive(const Vector<Arm> &arms) {
  Live &live = standing();
  const Arm first = arms.empty() ? Arm() : arms.front();
  if (live.track != first.track) lift();
  live.parted = live.parted || (live.taking && arms != live.arms);
  live.track = first.track;
  live.lane = first.lane;
  live.arms = arms;
}

auto SOUND::CONTROL::driven() -> Whole { return standing().track; }

auto SOUND::CONTROL::laned() -> Whole { return standing().lane; }

auto SOUND::CONTROL::arms() -> const Vector<Arm> & { return standing().arms; }

void SOUND::CONTROL::seat(const String &session, const Vector<Seat> &seats) {
  Live &live = standing();
  if (live.taking || live.closing) return;
  live.session = session;
  if (seats == live.seats) return;
  live.seats = seats;
  JOURNAL::forget();
}

auto SOUND::CONTROL::seats() -> const Vector<Seat> & {
  const Live &live = standing();
  return live.taking || live.closing ? live.take.seats : live.seats;
}

auto SOUND::CONTROL::fed(Whole seat) -> Flag {
  const Take &take = standing().take;
  if (!standing().taking || seat >= take.seats.size()) return false;
  const Seat &one = take.seats[seat];
  if (one.kind == KIND::AUDIO)
    return JOURNAL::GET::frames(
             one.source == NONE ? JOURNAL::Feed::DEVICE : JOURNAL::Feed::MIX,
             one.source == NONE ? 0 : one.source) != 0;
  return std::ranges::contains(take.notes, seat, &Played::seat) ||
         std::ranges::contains(take.held, seat, &Played::seat) ||
         std::ranges::contains(take.dialled, seat, &Dialled::seat);
}
