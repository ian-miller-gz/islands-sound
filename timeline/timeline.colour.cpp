// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "timeline.colour.hpp"
#include "timeline.hush.hpp"
#include "timeline.internal.hpp"

namespace COLOUR = SOUND::ARRANGEMENT::TRACK::COLOUR;

auto SOUND::TIMELINE::colour(Whole track, Whole colour) -> Flag {
  Vector<ARRANGEMENT::Track> &tracks = standing().tracks;
  if (track >= tracks.size() || colour >= COLOUR::COUNT) return false;
  tracks[track].colour = colour;
  return true;
}

void SOUND::TIMELINE::painted() {
  Vector<ARRANGEMENT::Track> &tracks = standing().tracks;
  for (Whole index = 0; index < tracks.size(); ++index)
    if (tracks[index].colour == NONE)
      tracks[index].colour = (index % COLOUR::HUES) * COLOUR::TONES;
}

namespace {
using namespace SOUND;

struct Seat {
  Flag *muted = nullptr, *solo = nullptr;
};

auto seat(Whole track, Whole lane) -> Seat {
  Vector<ARRANGEMENT::Track> &tracks = TIMELINE::standing().tracks;
  if (track >= tracks.size()) return {};
  ARRANGEMENT::Track &held = tracks[track];
  if (lane == NONE) return {&held.muted, &held.solo};
  if (lane >= held.lanes.size()) return {};
  return {&held.lanes[lane].muted, &held.lanes[lane].solo};
}

}  // namespace

auto SOUND::TIMELINE::mute(Whole track, Whole lane, Flag on) -> Flag {
  const Seat seat = ::seat(track, lane);
  if (seat.muted == nullptr) return false;
  *seat.muted = on;
  return true;
}

auto SOUND::TIMELINE::muted(Whole track, Whole lane) -> Flag {
  const Seat seat = ::seat(track, lane);
  return seat.muted != nullptr && *seat.muted;
}

auto SOUND::TIMELINE::solo(Whole track, Whole lane, Flag on) -> Flag {
  const Seat seat = ::seat(track, lane);
  if (seat.solo == nullptr) return false;
  *seat.solo = on;
  return true;
}

auto SOUND::TIMELINE::soloed(Whole track, Whole lane) -> Flag {
  const Seat seat = ::seat(track, lane);
  return seat.solo != nullptr && *seat.solo;
}

auto SOUND::TIMELINE::reorder(Whole from, Whole to) -> Flag {
  Vector<ARRANGEMENT::Track> &tracks = standing().tracks;
  if (from >= tracks.size() || to >= tracks.size()) return false;
  if (from < to)
    std::rotate(
      tracks.begin() + from, tracks.begin() + from + 1,
      tracks.begin() + to + 1);
  else
    std::rotate(
      tracks.begin() + to, tracks.begin() + from, tracks.begin() + from + 1);
  return true;
}
