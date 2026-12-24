// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../timeline.hpp"
#include "../commands.hpp"
#include "commands.landed.hpp"

namespace {
using namespace SOUND;
using ARRANGEMENT::TRACK::Lane;

constexpr STRING::Hot MADE = "Recovered";

auto tracked(CONTROL::Take &take, const CONTROL::Seat &seat) -> Whole {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (seat.root.empty()) return seat.track < tracks.size() ? seat.track : NONE;
  for (Whole at = 0; at < tracks.size(); ++at)
    if (tracks[at].root == seat.root) return at;
  const String gone = seat.root;
  const Whole made = COMMANDS::track(::MADE, true);
  if (made == NONE) return NONE;
  for (CONTROL::Seat &one : take.seats)
    if (one.root == gone) one.root = TIMELINE::held().tracks[made].root;
  return made;
}

}  // namespace

auto SOUND::COMMANDS::LANDED::seated(CONTROL::Take &take, Whole row)
  -> CONTROL::Arm {
  const Whole track = ::tracked(take, take.seats[row]);
  if (track == NONE) return {};
  const CONTROL::Seat &seat = take.seats[row];
  const Vector<Lane> &lanes = TIMELINE::held().tracks[track].lanes;
  if (seat.lane < lanes.size() && lanes[seat.lane].kind == seat.kind)
    return {.track = track, .lane = seat.lane};
  return {.track = track, .lane = landing(track, seat.kind)};
}
