// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../graph.hpp"
#include "../kind.hpp"
#include "../render.hpp"
#include "../text.hpp"
#include "../timeline.hpp"
#include "views.routes.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot CHANNEL = "routes.channel";
constexpr Whole FIRST = 1;

}  // namespace

auto SOUND::VIEWS::routed(Whole track, Whole lane) -> Route {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (track >= tracks.size() || lane >= tracks[track].lanes.size()) return {};
  if (!KIND::channelled(tracks[track].lanes[lane].kind)) return {};
  const String &root = tracks[track].root;
  Route route;
  const Whole channel = GRAPH::GET::channel(root, lane);
  if (channel < KIND::CHANNELS)
    route.channel = TEXT::fill(::CHANNEL, channel + ::FIRST);
  for (const GRAPH::Destination &each : GRAPH::destinations(root, lane))
    (each.wired ? route.wires : route.holders).push_back(named(each.node));
  const Flag mapped = GRAPH::at(tracks[track].lanes[lane].map) != NONE;
  route.lost = route.holders.empty() && route.wires.empty() && !mapped &&
               !RENDER::pedalled(track, lane);
  return route;
}
