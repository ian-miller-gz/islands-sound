// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../graph.hpp"
#include "../kind.hpp"
#include "../timeline.hpp"
#include "views.deck.suited.hpp"

namespace {
using namespace SOUND;
using CONTROL::Arm;

auto first(Whole track, Whole kind) -> Whole {
  const Vector<ARRANGEMENT::TRACK::Lane> &lanes =
    TIMELINE::held().tracks[track].lanes;
  for (Whole lane = 0; lane < lanes.size(); ++lane)
    if (lanes[lane].kind == kind) return lane;
  return NONE;
}

auto wired(Whole track) -> Vector<Arm> {
  const ARRANGEMENT::Track &held = TIMELINE::held().tracks[track];
  const String taking = GRAPH::recorder(held.root);
  Vector<Arm> arms;
  if (taking.empty()) return arms;
  for (Whole lane = 0; lane < held.lanes.size(); ++lane)
    if (
      held.lanes[lane].kind == KIND::AUDIO &&
      GRAPH::joined(taking, Side::IN, lane) != 0)
      arms.push_back({.track = track, .lane = lane});
  return arms;
}

}  // namespace

auto SOUND::VIEWS::DECK::suited(Whole track) -> Vector<Arm> {
  if (track >= TIMELINE::held().tracks.size()) return {};
  const Vector<Arm> arms = ::wired(track);
  if (!arms.empty()) return arms;
  const Whole notes = ::first(track, KIND::NOTES);
  const Whole audio = ::first(track, KIND::AUDIO);
  const Flag played =
    notes != NONE &&
    GRAPH::joined(TIMELINE::held().tracks[track].root, Side::OUT, notes) != 0;
  const Whole lane = played || audio == NONE ? notes : audio;
  if (lane == NONE) return {};
  return {{.track = track, .lane = lane}};
}
