// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../inventory.hpp"
#include "../timeline.hpp"
#include "commands.song.internal.hpp"
#include "commands.tracks.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::COMMANDS;
using ARRANGEMENT::TRACK::Lane;

void gained(const SONG::Strip &strip, Edit &edit) {
  const Vector<Lane> &lanes = TIMELINE::held().tracks[strip.track].lanes;
  for (Whole lane = 0; lane < lanes.size(); ++lane) {
    if (std::ranges::contains(strip.lanes, lane)) {
      edit.lanes.push_back(COMMANDS::laning(strip.track, lane));
      continue;
    }
    const Vector<ARRANGEMENT::TRACK::LANE::Clip> &clips = lanes[lane].clips;
    for (Whole clip = 0; clip < clips.size(); ++clip)
      edit.placements.push_back(
        {.track = strip.track,
         .lane = lane,
         .placement = clip,
         .span = clips[clip]});
  }
  for (const String &name : strip.nodes)
    edit.graph.nodes.push_back(GRAPH::held().nodes[GRAPH::at(name)]);
  edit.graph.wires.insert(
    edit.graph.wires.end(), strip.wires.begin(), strip.wires.end());
}

}  // namespace

auto SOUND::COMMANDS::SONG::empty(const Lane &lane) -> Flag {
  return lane.clips.empty() && lane.outtakes.empty() && lane.map.empty();
}

auto SOUND::COMMANDS::SONG::laned(Strip &strip, Whole kind) -> Whole {
  const Vector<Lane> &lanes = TIMELINE::held().tracks[strip.track].lanes;
  for (Whole lane = 0; lane < lanes.size(); ++lane)
    if (lanes[lane].kind == kind && empty(lanes[lane])) return lane;
  const Whole lane = COMMANDS::grown(strip.track, kind);
  if (lane != NONE) strip.lanes.push_back(lane);
  return lane;
}

void SOUND::COMMANDS::SONG::aimed(
  const Strip &strip, Whole lane, const String &node, const String &name,
  Edit &edit) {
  if (strip.stood && !std::ranges::contains(strip.lanes, lane)) {
    edit.maps.push_back(
      {.track = strip.track, .lane = lane, .map = node, .stood = {}});
    stated(
      edit, HISTORY::WORD::NAME, std::format("{} {}", strip.track, lane), name);
  }
  TIMELINE::map(strip.track, lane, node);
  TIMELINE::name(strip.track, lane, name);
}

void SOUND::COMMANDS::SONG::placed(
  const Strip &strip, Whole lane, const String &name, const Stock &content,
  const Laying &laying) {
  const Whole stock = INVENTORY::add(name, content.kind);
  if (stock == NONE) return;
  const Whole frames = laying.framed(laying.length);
  INVENTORY::content(stock, content);
  INVENTORY::length(
    stock, content.kind == KIND::NOTES ? laying.length : frames);
  TIMELINE::place(
    INVENTORY::held(), strip.track, lane,
    {.stock = stock, .at = laying.frame, .frames = frames});
}

void SOUND::COMMANDS::SONG::recorded(const Strip &strip, Laying &laying) {
  Edit &edit = laying.edit;
  if (strip.stood) return ::gained(strip, edit);
  const Graph facts = COMMANDS::claimed(strip.root);
  edit.graph.nodes.insert(
    edit.graph.nodes.end(), facts.nodes.begin(), facts.nodes.end());
  edit.graph.wires.insert(
    edit.graph.wires.end(), facts.wires.begin(), facts.wires.end());
  edit.rows.push_back(
    {.track = strip.track, .row = TIMELINE::held().tracks[strip.track]});
}
