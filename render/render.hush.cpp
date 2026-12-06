// SPDX-License-Identifier: AGPL-3.0-or-later
#include "render.hush.hpp"

#include "../graph.hpp"
#include "../timeline.hpp"
#include "render.hpp"

namespace {
using namespace SOUND;
using Rest = RENDER::HUSH::Rest;

Vector<Rest> planned;

auto master(const ARRANGEMENT::Track &track) -> Flag {
  const Whole clock = GRAPH::at(GRAPH::clock());
  return clock != NONE && GRAPH::held().nodes[clock].claim == track.root;
}

auto favoured(const ARRANGEMENT::Track &track) -> Flag {
  Flag solo = track.solo;
  for (const ARRANGEMENT::TRACK::Lane &lane : track.lanes)
    solo = solo || lane.solo;
  return solo;
}

auto contested(const ARRANGEMENT::Track &track) -> Flag {
  if (::master(track)) return false;
  for (const ARRANGEMENT::Track &peer : TIMELINE::held().tracks)
    if (peer.bus == track.bus && !::master(peer) && ::favoured(peer))
      return true;
  return false;
}

auto rest(const ARRANGEMENT::Track &track) -> Rest {
  const Flag contest = ::contested(track);
  Rest rest = {.whole = track.muted || (contest && !::favoured(track))};
  for (const ARRANGEMENT::TRACK::Lane &lane : track.lanes)
    rest.outs.push_back(
      rest.whole || lane.muted || (contest && !track.solo && !lane.solo));
  return rest;
}

}  // namespace

auto SOUND::RENDER::HUSH::stated() -> Vector<Rest> {
  Vector<Rest> rests(GRAPH::held().nodes.size());
  for (const ARRANGEMENT::Track &track : TIMELINE::held().tracks) {
    const Whole node = track.root.empty() ? NONE : GRAPH::at(track.root);
    if (node != NONE) rests[node] = ::rest(track);
  }
  return rests;
}

auto SOUND::RENDER::HUSH::drifted() -> Flag { return stated() != ::planned; }

void SOUND::RENDER::HUSH::carried(const Vector<Rest> &rests) {
  ::planned = rests;
}

auto SOUND::RENDER::resting() -> Whole {
  Whole count = 0;
  for (const HUSH::Rest &rest : HUSH::stated()) count += rest.whole ? 1 : 0;
  return count;
}
