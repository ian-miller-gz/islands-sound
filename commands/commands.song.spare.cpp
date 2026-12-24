// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../timeline.hpp"
#include "commands.song.internal.hpp"
#include "commands.tracks.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::COMMANDS;

auto spare() -> Whole {
  if (HISTORY::held().edits.size() > HISTORY::held().undone) return NONE;
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  Whole found = NONE;
  for (Whole track = 0; track < tracks.size(); ++track) {
    if (tracks[track].bus) continue;
    if (found != NONE) return NONE;
    if (!std::ranges::all_of(tracks[track].lanes, SONG::empty)) return NONE;
    found = track;
  }
  if (found == NONE || !GRAPH::rooted(tracks[found].root)) return NONE;
  for (const Node &node : GRAPH::held().nodes)
    if (node.claim == tracks[found].root && node.seat == Node::PLUGIN)
      return NONE;
  return found;
}

}  // namespace

auto SOUND::COMMANDS::SONG::stripped(const String &name, Laying &laying)
  -> Strip {
  const Edit &edit = laying.edit;
  const Whole stood =
    edit.rows.empty() && edit.placements.empty() ? ::spare() : NONE;
  const Whole track = stood == NONE ? COMMANDS::made(name, true) : stood;
  if (stood != NONE)
    stated(laying.edit, HISTORY::WORD::NAME, std::format("{}", stood), name);
  return {
    .track = track,
    .root = TIMELINE::held().tracks[track].root,
    .stood = stood != NONE,
    .lanes = {},
    .nodes = {},
    .wires = {}};
}
