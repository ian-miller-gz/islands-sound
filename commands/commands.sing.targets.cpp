// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../graph.hpp"
#include "../timeline.hpp"
#include "commands.sing.hpp"

using namespace SOUND;

auto SOUND::COMMANDS::SING::targets() -> Vector<Target> {
  Vector<Target> targets{{.kind = Target::TRACK}, {.kind = Target::FRESH}};
  if (!held()) return targets;
  const MELODY::Place place = SING::place();
  const Vector<ARRANGEMENT::TRACK::Lane> &lanes =
    TIMELINE::held().tracks[seat().track].lanes;
  for (Whole lane = 0; lane < lanes.size(); ++lane)
    if (
      lanes[lane].kind == KIND::NOTES &&
      !TIMELINE::crossed(
        seat().track, lane, place.at, place.at + place.frames, NONE))
      targets.push_back({.kind = Target::LANE, .lane = lane});
  return targets;
}

auto SOUND::COMMANDS::SING::offered() -> Target {
  const Whole track = seat().track;
  if (track == NONE) return {};
  for (const Target &target : targets())
    if (target.kind == Target::LANE && played(track, target.lane))
      return target;
  const Vector<ARRANGEMENT::TRACK::Lane> &lanes =
    TIMELINE::held().tracks[track].lanes;
  for (Whole lane = 0; lane < lanes.size(); ++lane)
    if (lanes[lane].kind == KIND::NOTES && played(track, lane))
      return {.kind = Target::FRESH};
  return {.kind = Target::TRACK};
}
