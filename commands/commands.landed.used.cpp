// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../history.hpp"
#include "../timeline.hpp"
#include "commands.landed.hpp"

namespace {
using namespace SOUND;
using ARRANGEMENT::TRACK::LANE::Clip;

auto kept(Whole track, Whole lane, Whole outtake) -> const Clip * {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (track >= tracks.size() || lane >= tracks[track].lanes.size())
    return nullptr;
  const Vector<Clip> &clips = tracks[track].lanes[lane].outtakes;
  return outtake < clips.size() ? &clips[outtake] : nullptr;
}

auto covered(Whole track, Whole lane, const Clip &take) -> Vector<Placement> {
  const Vector<Clip> &clips = TIMELINE::held().tracks[track].lanes[lane].clips;
  Vector<Placement> gone;
  for (Whole at = clips.size(); at > 0; --at) {
    const Clip &one = clips[at - 1];
    if (one.at < take.at + take.frames && take.at < one.at + one.frames)
      gone.insert(gone.begin(), {track, lane, at - 1, one, {}});
  }
  return gone;
}

void shelved(const Vector<Placement> &gone) {
  for (Whole back = gone.size(); back > 0; --back) {
    const Placement &one = gone[back - 1];
    TIMELINE::lift(one.track, one.lane, one.placement);
  }
  for (const Placement &one : gone)
    TIMELINE::spare(one.track, one.lane, one.span);
}

}  // namespace

auto SOUND::COMMANDS::used(Whole track, Whole lane, Whole outtake) -> Flag {
  const Clip *found = ::kept(track, lane, outtake);
  if (found == nullptr) return false;
  const Clip take = *found;
  const Vector<Placement> gone = ::covered(track, lane, take);
  const Vector<Clip> stood = LANDED::outtakes(track, lane);
  ::shelved(gone);
  const Whole at = TIMELINE::restore(track, lane, outtake, take.at);
  if (at == NONE) return false;
  HISTORY::record(
    {.act = LANDED::RESTORED,
     .placements = {{track, lane, at, take, take}},
     .gone = gone,
     .shelved = LANDED::shelved(track, lane, stood)});
  return true;
}

auto SOUND::COMMANDS::discarded(Whole track, Whole lane, Whole outtake)
  -> Flag {
  const Clip *found = ::kept(track, lane, outtake);
  if (found == nullptr) return false;
  const Clip take = *found;
  const Vector<Clip> stood = LANDED::outtakes(track, lane);
  TIMELINE::unspare(track, lane, take, outtake);
  HISTORY::record(
    {.act = LANDED::DISCARDED,
     .verb = Edit::REMOVED,
     .shelved = LANDED::shelved(track, lane, stood)});
  return true;
}
