// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../render.hpp"
#include "../timeline.hpp"
#include "diagnosis.internal.hpp"

namespace {
using namespace SOUND;
using DIAGNOSIS::Cause;
using DIAGNOSIS::named;

constexpr STRING::Hot MUTED = "why.track.muted";
constexpr STRING::Hot RESTED = "why.lane.muted";
constexpr STRING::Hot SOLOED = "why.solo.track";
constexpr STRING::Hot SINGLED = "why.solo.lane";
constexpr STRING::Hot BYPASSED = "why.lane.bypassed";

auto soloist(Whole track, Whole lane) -> DIAGNOSIS::Subject {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  for (Whole peer = 0; peer < tracks.size(); ++peer) {
    if (tracks[peer].bus != tracks[track].bus) continue;
    if (tracks[peer].solo && peer != track) return {.track = peer};
    for (Whole seat = 0; seat < tracks[peer].lanes.size(); ++seat)
      if (tracks[peer].lanes[seat].solo && (peer != track || seat != lane))
        return {.track = peer, .lane = seat};
  }
  return {};
}

auto placed(Cause cause, Whole track, Whole lane) -> Cause {
  cause.place = DIAGNOSIS::TRACK;
  cause.at = {.track = track, .lane = lane};
  if (lane != NONE) cause.said.push_back(named(track, lane));
  cause.said.push_back(named(track));
  return cause;
}

auto shadowed(Whole track, Whole lane) -> Cause {
  const DIAGNOSIS::Subject by = ::soloist(track, lane);
  if (by.track == NONE) return {};
  return ::placed(
    {.key = by.lane == NONE ? ::SOLOED : ::SINGLED,
     .repair = DIAGNOSIS::UNSOLO},
    by.track, by.lane);
}

auto muted(Whole track, Whole lane) -> Cause {
  return ::placed(
    {.key = lane == NONE ? ::MUTED : ::RESTED, .repair = DIAGNOSIS::UNMUTE},
    track, lane);
}

}  // namespace

auto SOUND::DIAGNOSIS::hushed(Whole track, Whole lane) -> Cause {
  if (TIMELINE::muted(track, NONE)) return ::muted(track, NONE);
  if (lane != NONE && TIMELINE::muted(track, lane)) return ::muted(track, lane);
  const String &root = TIMELINE::held().tracks[track].root;
  const Whole node = GRAPH::at(root);
  if (node == NONE) return {};
  const RENDER::HUSH::Rest rest = RENDER::HUSH::stated()[node];
  const Flag still = lane < rest.outs.size() && rest.outs[lane];
  if (rest.whole || still) return ::shadowed(track, lane);
  if (lane == NONE || !GRAPH::bypassed(root, lane)) return {};
  Cause cause = ::placed({.key = ::BYPASSED, .repair = ADMIT}, track, lane);
  cause.place = DEVICE;
  cause.at.node = root;
  return cause;
}
