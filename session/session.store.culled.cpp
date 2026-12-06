// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../kind.hpp"
#include "session.store.internal.hpp"

using namespace SOUND;

namespace {

auto held(const ARRANGEMENT::TRACK::Lane &lane) -> Flag {
  return !lane.clips.empty() || !lane.outtakes.empty() || !lane.map.empty();
}

auto bare(const ARRANGEMENT::TRACK::Lane &lane) -> Flag {
  return lane.kind == KIND::DATA && !::held(lane);
}

auto idle(const ARRANGEMENT::TRACK::Lane &lane) -> Flag {
  return KIND::resting(lane.kind) && !::held(lane);
}

void shed(Graph &wiring, const String &root, Whole out) {
  Vector<Wire> kept;
  for (Wire &wire : wiring.wires) {
    if (wire.from == root && wire.out == out) continue;
    if (wire.from == root && wire.out > out) --wire.out;
    kept.push_back(wire);
  }
  wiring.wires = kept;
}

void dropped(ARRANGEMENT::Track &track, Graph &wiring, Whole lane) {
  track.lanes.erase(track.lanes.begin() + lane);
  if (!track.root.empty()) ::shed(wiring, track.root, lane);
}

}  // namespace

void SOUND::SESSION::rested(Arrangement &tracks, Graph &wiring) {
  for (ARRANGEMENT::Track &track : tracks.tracks)
    while (!track.lanes.empty() && ::idle(track.lanes.back()))
      ::dropped(track, wiring, track.lanes.size() - 1);
}

void SOUND::SESSION::culled(Whole schema, Arrangement &tracks, Graph &wiring) {
  if (schema >= KINDED && schema < OPTED)
    for (ARRANGEMENT::Track &track : tracks.tracks)
      for (Whole lane = track.lanes.size(); lane-- > 0;)
        if (::bare(track.lanes[lane])) ::dropped(track, wiring, lane);
  rested(tracks, wiring);
}
