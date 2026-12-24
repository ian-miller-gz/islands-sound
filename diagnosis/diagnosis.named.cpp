// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../timeline.hpp"
#include "diagnosis.internal.hpp"

auto SOUND::DIAGNOSIS::held(Whole node) -> const Node & {
  return GRAPH::held().nodes[node];
}

auto SOUND::DIAGNOSIS::entered(const String &root) -> Whole {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  for (Whole track = 0; track < tracks.size(); ++track)
    if (!root.empty() && tracks[track].root == root) return track;
  return NONE;
}

auto SOUND::DIAGNOSIS::named(const Node &node) -> String {
  const Whole track = node.seat == Node::ROOT ? entered(node.name) : NONE;
  return track == NONE ? node.name : named(track);
}

auto SOUND::DIAGNOSIS::named(Whole track) -> String {
  return TIMELINE::held().tracks[track].name;
}

auto SOUND::DIAGNOSIS::named(Whole track, Whole lane) -> String {
  return COMMANDS::titled(track, lane);
}

auto SOUND::DIAGNOSIS::gives(const Node &node) -> Flag {
  return first(node.outs, KIND::AUDIO) != NONE;
}

auto SOUND::DIAGNOSIS::takes(const Node &node) -> Flag {
  return first(node.ins, KIND::AUDIO) != NONE;
}

auto SOUND::DIAGNOSIS::sounds(Whole track, Whole lane) -> Flag {
  const Whole kind = TIMELINE::held().tracks[track].lanes[lane].kind;
  return kind == KIND::AUDIO || kind == KIND::NOTES;
}
