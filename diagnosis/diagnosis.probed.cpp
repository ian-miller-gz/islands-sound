// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../timeline.hpp"
#include "diagnosis.internal.hpp"

namespace {
using namespace SOUND;
using DIAGNOSIS::Probe;

auto subjected(const DIAGNOSIS::Subject &subject, Whole track) -> Probe {
  const Whole node = DIAGNOSIS::hub(subject);
  if (node != NONE && DIAGNOSIS::held(node).seat != Node::ROOT)
    return {{{.node = DIAGNOSIS::held(node).name}}, node};
  const Whole on =
    node == NONE ? track : DIAGNOSIS::entered(DIAGNOSIS::held(node).name);
  return {COMMANDS::leaving(TIMELINE::held().tracks[on].root), node};
}

}  // namespace

auto SOUND::DIAGNOSIS::probed(const Subject &subject, const Voice &voice)
  -> Vector<Probe> {
  const Whole goal = GRAPH::at(GRAPH::clock());
  const Whole root = GRAPH::at(TIMELINE::held().tracks[voice.track].root);
  Vector<Probe> probes = {
    ::subjected(subject, voice.track), {{{.node = GRAPH::clock()}}, goal}};
  for (const Spot &spot : reached({root, voice.lane})) {
    const Node &node = held(spot.node);
    if (node.seat != Node::PLUGIN || !gives(node)) continue;
    if (among(reached(spot), goal))
      probes.push_back({{{.node = node.name}}, spot.node});
  }
  return probes;
}
