// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../history.hpp"
#include "../kind.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "commands.landed.hpp"

namespace {
using namespace SOUND;

auto lasting(const ARRANGEMENT::TRACK::LANE::Clip &kept, Whole at) -> Whole {
  const Whole pulses =
    TRANSPORT::pulsed(kept.at + kept.frames) - TRANSPORT::pulsed(kept.at);
  const Whole closes = TRANSPORT::framed(TRANSPORT::pulsed(at) + pulses);
  return closes > at ? closes - at : kept.frames;
}

}  // namespace

auto SOUND::COMMANDS::restored(Whole track, Whole lane, Whole outtake, Whole at)
  -> Flag {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (track >= tracks.size() || lane >= tracks[track].lanes.size())
    return false;
  const Vector<ARRANGEMENT::TRACK::LANE::Clip> kept =
    LANDED::outtakes(track, lane);
  if (outtake >= kept.size()) return false;
  const ARRANGEMENT::TRACK::LANE::Clip shelved = kept[outtake];
  const Whole frames = tracks[track].lanes[lane].kind == KIND::NOTES
                         ? ::lasting(shelved, at)
                         : shelved.frames;
  const Whole placement = TIMELINE::restore(track, lane, outtake, at, frames);
  if (placement == NONE) return false;
  HISTORY::record(
    {.act = LANDED::RESTORED,
     .placements =
       {{.track = track,
         .lane = lane,
         .placement = placement,
         .span = TIMELINE::held().tracks[track].lanes[lane].clips[placement],
         .was = shelved}},
     .shelved = LANDED::shelved(track, lane, kept)});
  return true;
}
