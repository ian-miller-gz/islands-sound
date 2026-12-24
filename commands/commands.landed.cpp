// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../control.hpp"
#include "../history.hpp"
#include "../timeline.hpp"
#include "commands.landed.hpp"

namespace {
using namespace SOUND;
using ARRANGEMENT::TRACK::Lane;

auto before(const Vector<ARRANGEMENT::Track> &stood, Whole track)
  -> Vector<Lane> {
  const String &root = TIMELINE::held().tracks[track].root;
  if (root.empty())
    return track < stood.size() ? stood[track].lanes : Vector<Lane>();
  for (const ARRANGEMENT::Track &one : stood)
    if (one.root == root) return one.lanes;
  return {};
}

}  // namespace

auto SOUND::COMMANDS::landing(Whole track, Whole kind) -> Whole {
  const Vector<Lane> &lanes = TIMELINE::held().tracks[track].lanes;
  for (const CONTROL::Arm &arm : CONTROL::arms())
    if (
      arm.track == track && arm.lane < lanes.size() &&
      lanes[arm.lane].kind == kind)
      return arm.lane;
  for (Whole at = 0; at < lanes.size(); ++at)
    if (lanes[at].kind == kind) return at;
  return laned(track, kind);
}

void SOUND::COMMANDS::covered(
  Whole track, Whole lane, Whole opens, Whole closes) {
  Vector<ARRANGEMENT::TRACK::LANE::Clip> moved, deleted;
  TIMELINE::bump(track, lane, opens, closes, moved, deleted);
}

auto SOUND::COMMANDS::LANDED::laid(CONTROL::Take &take) -> Flag {
  const Vector<ARRANGEMENT::Track> stood = TIMELINE::held().tracks;
  HISTORY::begin();
  noted(take);
  sounded(take);
  dialled(take);
  ridden(take);
  Flag kept = false;
  for (Whole track = 0; track < TIMELINE::held().tracks.size(); ++track)
    kept = recorded(track, ::before(stood, track)) || kept;
  HISTORY::end();
  return kept;
}
