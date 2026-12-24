// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../graph.hpp"
#include "../kind.hpp"
#include "../timeline.hpp"
#include "commands.live.hpp"
#include "commands.wires.hpp"

namespace {
using namespace SOUND;
using CONTROL::Heard;
using CONTROL::Seat;
using CONTROL::Struck;

auto reached(const Heard &heard, Whole kind, Flag &loose)
  -> Vector<GRAPH::Reach> {
  Vector<GRAPH::Reach> found;
  for (const String &node : GRAPH::inputs()) {
    if (heard.device.empty() || !COMMANDS::admits(node, heard)) continue;
    const Vector<GRAPH::Reach> reaches = GRAPH::reaches(node, kind);
    loose = loose && reaches.empty() && GRAPH::sinks(node, kind).empty();
    for (Whole at = 0; at < reaches.size(); ++at)
      if (COMMANDS::chosen(reaches, at, heard.message.channel))
        found.push_back(reaches[at]);
  }
  return found;
}

auto sat(const Heard &heard, Whole kind) -> Vector<Whole> {
  Flag loose = true;
  const Vector<GRAPH::Reach> reaches = ::reached(heard, kind, loose);
  const Vector<Seat> &seats = CONTROL::seats();
  Vector<Whole> rows;
  for (Whole row = 0; row < seats.size(); ++row) {
    const Seat &seat = seats[row];
    const Flag wired =
      std::ranges::any_of(reaches, [&](const GRAPH::Reach &one) {
        return one.root == seat.root &&
               (seat.lane == NONE || one.lane == seat.lane);
      });
    if (seat.kind == kind && (loose || wired)) rows.push_back(row);
  }
  return rows;
}

auto brought(Whole edge) -> Heard {
  for (const Heard &heard : CONTROL::heard())
    if (heard.edge == edge) return heard;
  return {};
}

void struck(Whole edge) {
  const Struck &one = CONTROL::arrived()[edge];
  if (one.edge.kind != AUDIO::PLUGIN::Event::NOTE_ON) return CONTROL::lift(one);
  for (const Whole seat : ::sat(::brought(edge), KIND::NOTES))
    CONTROL::strike(seat, one);
}

auto armed() -> Vector<Whole> {
  Vector<Whole> tracks;
  for (const CONTROL::Arm &arm : CONTROL::arms())
    if (!std::ranges::contains(tracks, arm.track)) tracks.push_back(arm.track);
  if (!CONTROL::reel().armed && tracks.size() > 1) tracks.resize(1);
  return tracks;
}

}  // namespace

void SOUND::COMMANDS::LIVE::loose(const Vector<Whole> &delivered) {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  const Vector<Struck> &arrived = CONTROL::arrived();
  for (const Whole track : ::armed()) {
    if (track >= tracks.size() || tracks[track].root.empty()) continue;
    for (Whole at = 0; at < arrived.size(); ++at)
      if (!std::ranges::contains(delivered, at))
        GRAPH::hand(tracks[track].root, arrived[at].edge, arrived[at].arrived);
  }
}

void SOUND::COMMANDS::LIVE::taken() {
  if (!CONTROL::reel().armed) return;
  for (Whole at = 0; at < CONTROL::arrived().size(); ++at) ::struck(at);
  for (const Heard &heard : CONTROL::heard())
    if (heard.message.kind == MIDI::Message::CONTROL && !heard.mapped)
      for (const Whole seat : ::sat(heard, KIND::CONTROL))
        CONTROL::dial(seat, heard);
}
