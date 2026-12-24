// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../history.hpp"
#include "../../timeline.hpp"
#include "acts.internal.hpp"
#include "choice.internal.hpp"

auto SOUND::VIEWS::ARRANGEMENT::lift(Whole track, Whole lane, Whole placement)
  -> Flag {
  const Vector<SOUND::ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (track >= tracks.size() || lane >= tracks[track].lanes.size())
    return false;
  const auto &clips = tracks[track].lanes[lane].clips;
  if (placement >= clips.size()) return false;
  const Placement covered = {track, lane, placement, clips[placement]};
  if (!TIMELINE::lift(track, lane, placement)) return false;
  HISTORY::record(
    {.act = "lift", .verb = Edit::REMOVED, .placements = {covered}});
  return true;
}

auto SOUND::VIEWS::ARRANGEMENT::lifted(const Vector<Whole> &rows) -> Flag {
  const Vector<Box> &laid = boxes();
  Vector<Placement> covered;
  for (const Whole row : rows) {
    if (row >= laid.size()) continue;
    const Box &box = laid[row];
    const auto &clips =
      TIMELINE::held().tracks[box.track].lanes[box.lane].clips;
    if (box.placement < clips.size())
      covered.push_back(
        {box.track, box.lane, box.placement, clips[box.placement]});
  }
  if (covered.empty()) return false;
  for (Whole back = covered.size(); back > 0; --back) {
    const Placement &one = covered[back - 1];
    if (!TIMELINE::lift(one.track, one.lane, one.placement)) return false;
  }
  HISTORY::record(
    {.act = "lift", .verb = Edit::REMOVED, .placements = covered});
  chosen({});
  return true;
}
