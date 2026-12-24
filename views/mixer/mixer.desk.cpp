// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../graph.hpp"
#include "../../text.hpp"
#include "../../timeline.hpp"
#include "../views.stamp.hpp"
#include "mixer.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::MIXER::Desk;
using VIEWS::MIXER::Send;
using VIEWS::MIXER::Strip;

constexpr STRING::Hot SENDS = "mixer.sends";

auto master() -> String { return GRAPH::claimed(GRAPH::clock()); }

auto plugged(const String &node, const String &root) -> Flag {
  const Whole at = GRAPH::at(node);
  if (at == NONE || node == GRAPH::clock()) return false;
  const Node &held = GRAPH::held().nodes[at];
  return held.seat == Node::PLUGIN && held.claim == root;
}

auto tracked(const String &root) -> Whole {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  for (Whole track = 0; track < tracks.size(); ++track)
    if (tracks[track].root == root) return track;
  return NONE;
}

auto sends(const Wire &wire, const String &root) -> Flag {
  if (wire.to == root || wire.to == ::master()) return false;
  if (wire.from != root && !::plugged(wire.from, root)) return false;
  const Node &from = GRAPH::held().nodes[GRAPH::at(wire.from)];
  return wire.out < from.outs.size() &&
         from.outs[wire.out].kind == KIND::AUDIO && GRAPH::rooted(wire.to);
}

void routes(Strip &strip) {
  for (const Wire &wire : GRAPH::held().wires) {
    if (!::sends(wire, strip.root)) continue;
    const Whole track = ::tracked(wire.to);
    if (track == NONE || std::ranges::count(strip.sends, track, &Send::track))
      continue;
    strip.sends.push_back(
      {TEXT::fill(::SENDS, TIMELINE::held().tracks[track].name), track});
  }
}

auto strip(Whole track) -> Strip {
  const ARRANGEMENT::Track &held = TIMELINE::held().tracks[track];
  Strip strip = {
    .track = track,
    .root = held.root,
    .name = held.name,
    .colour = held.colour};
  ::routes(strip);
  return strip;
}

auto fetched() -> Desk {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  const Whole last = ::tracked(::master());
  Desk desk;
  for (const Flag bus : {false, true})
    for (Whole track = 0; track < tracks.size(); ++track)
      if (
        tracks[track].bus == bus && track != last &&
        GRAPH::rooted(tracks[track].root))
        desk.strips.push_back(::strip(track));
  desk.mastered = last != NONE;
  if (desk.mastered) desk.strips.push_back(::strip(last));
  for (const Strip &one : desk.strips)
    desk.most = std::max(desk.most, one.sends.size());
  return desk;
}

}  // namespace

auto SOUND::VIEWS::MIXER::desk() -> const Desk & {
  static Desk held;
  static Stamp stamp;
  const Stamp now = stamped();
  if (now == stamp) return held;
  stamp = now;
  held = ::fetched();
  return held;
}
