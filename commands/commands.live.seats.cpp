// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../graph.hpp"
#include "../kind.hpp"
#include "../render.hpp"
#include "../session.hpp"
#include "../timeline.hpp"
#include "commands.live.hpp"
#include "commands.measure.hpp"

namespace {
using namespace SOUND;
using CONTROL::Arm;
using CONTROL::Seat;

auto numbered(const String &node, Whole in) -> Whole {
  static Vector<RENDER::TAP::Aim> known;
  for (const RENDER::TAP::Aim &one : known)
    if (one.node == node && one.in == in) return one.source;
  known.push_back({node, in, known.size()});
  return known.back().source;
}

auto wired(const String &root, Whole lane) -> Whole {
  const String taking = GRAPH::recorder(root);
  if (taking.empty()) return NONE;
  const Vector<Port> &ins = GRAPH::held().nodes[GRAPH::at(taking)].ins;
  if (lane >= ins.size() || ins[lane].kind != KIND::AUDIO) return NONE;
  if (GRAPH::joined(taking, Side::IN, lane) == 0) return NONE;
  return ::numbered(taking, lane);
}

void whole(Vector<Seat> &seats, Whole track) {
  const ARRANGEMENT::Track &held = TIMELINE::held().tracks[track];
  seats.push_back({held.root, track, NONE, KIND::NOTES, NONE});
  seats.push_back({held.root, track, NONE, KIND::AUDIO, NONE});
  for (Whole lane = 0; lane < held.lanes.size(); ++lane)
    if (const Whole source = ::wired(held.root, lane); source != NONE)
      seats.push_back({held.root, track, lane, KIND::AUDIO, source});
}

auto stated() -> Vector<Seat> {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  Vector<Seat> seats;
  for (const Arm &arm : CONTROL::arms()) {
    if (arm.track >= tracks.size()) continue;
    const ARRANGEMENT::Track &track = tracks[arm.track];
    if (arm.lane == NONE)
      ::whole(seats, arm.track);
    else if (arm.lane < track.lanes.size())
      seats.push_back(
        {track.root, arm.track, arm.lane, track.lanes[arm.lane].kind,
         ::wired(track.root, arm.lane)});
  }
  return seats;
}

}  // namespace

void SOUND::COMMANDS::LIVE::seated() {
  CONTROL::seat(SESSION::held().name, ::stated());
  Vector<RENDER::TAP::Aim> aims;
  Flag heard = false;
  for (const Seat &seat : CONTROL::seats()) {
    if (seat.source != NONE)
      aims.push_back({GRAPH::recorder(seat.root), seat.lane, seat.source});
    heard = heard || (seat.kind == KIND::AUDIO && seat.source == NONE);
  }
  RENDER::TAP::aim(aims);
  const CONTROL::Reel reel = CONTROL::reel();
  const Flag takes = reel.armed || reel.taking || reel.closing;
  CONTROL::listen((heard && takes) || MEASURE::running());
}

auto SOUND::COMMANDS::LIVE::taking(const String &node) -> Flag {
  if (!CONTROL::reel().taking) return false;
  const String root = GRAPH::rooted(node) ? node : GRAPH::claimed(node);
  return !root.empty() &&
         std::ranges::contains(CONTROL::seats(), root, &Seat::root);
}
