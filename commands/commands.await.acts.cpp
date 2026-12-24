// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../kind.hpp"
#include "../timeline.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot SNAPS = "await.quantize";
constexpr STRING::Hot JOINS = "await.join";

COMMANDS::Grid grid;
Float sense = 0.0f;

void snap(const Vector<TIMELINE::Placed> &clips) {
  const TIMELINE::Placed &at = clips.front();
  COMMANDS::quantized(at.track, at.lane, at.clip, ::grid, ::sense);
}

void join(const Vector<TIMELINE::Placed> &clips) {
  Vector<Whole> rows;
  for (const TIMELINE::Placed &at : clips) rows.push_back(at.clip);
  COMMANDS::joined(clips.front().track, clips.front().lane, rows);
}

}  // namespace

void SOUND::COMMANDS::AWAIT::quantize(
  const TIMELINE::Placed &at, const Grid &grid, Float sense) {
  if (grid.pulses == 0 && grid.frames == 0) return;
  ::grid = grid;
  ::sense = sense;
  ask({.name = ::SNAPS, .clips = {at}, .run = ::snap});
}

void SOUND::COMMANDS::AWAIT::join(
  Whole track, Whole lane, const Vector<Whole> &rows) {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (rows.empty() || track >= tracks.size()) return;
  if (lane >= tracks[track].lanes.size()) return;
  if (tracks[track].lanes[lane].kind != KIND::AUDIO)
    return void(joined(track, lane, rows));
  Vector<TIMELINE::Placed> clips;
  for (const Whole row : rows) clips.push_back({track, lane, row});
  ask({.name = ::JOINS, .clips = clips, .run = ::join});
}
