// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../kind.hpp"
#include "../timeline.hpp"
#include "commands.change.laid.hpp"

namespace {
using namespace SOUND;
using Clip = ARRANGEMENT::TRACK::LANE::Clip;

auto fetched(Whole track, Whole lane, Flag shelved) -> Vector<Clip> {
  return shelved ? TIMELINE::shelved(track, lane)
                 : TIMELINE::spans(track, lane);
}

auto same(const Clip &one, const Clip &two) -> Flag {
  return one.at == two.at && one.frames == two.frames && one.from == two.from;
}

}  // namespace

auto SOUND::COMMANDS::CHANGE::laid(const Change &change, Flag shelved)
  -> Vector<Placement> {
  Vector<Placement> stood;
  if (!relays(change)) return stood;
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  for (Whole track = 0; track < tracks.size(); ++track)
    for (Whole lane = 0; lane < tracks[track].lanes.size(); ++lane) {
      if (!TIMELINE::musical(tracks[track].lanes[lane].kind)) continue;
      const Vector<Clip> held = ::fetched(track, lane, shelved);
      for (Whole at = 0; at < held.size(); ++at)
        stood.push_back(
          {.track = track, .lane = lane, .placement = at, .was = held[at]});
    }
  return stood;
}

auto SOUND::COMMANDS::CHANGE::relaid(Vector<Placement> laid, Flag shelved)
  -> Vector<Placement> {
  Vector<Placement> moved;
  for (Placement &one : laid) {
    const Vector<Clip> spans = ::fetched(one.track, one.lane, shelved);
    if (one.placement >= spans.size()) continue;
    one.span = spans[one.placement];
    if (!::same(one.span, one.was)) moved.push_back(one);
  }
  return moved;
}
