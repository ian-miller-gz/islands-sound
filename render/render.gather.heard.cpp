// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../kind.hpp"
#include "render.gather.hpp"

void SOUND::RENDER::GATHER::heard(Wave &wave, Whole node) {
  const GRAPH::Plan &plan = GRAPH::played();
  if (node >= plan.hearings.size()) return;
  for (const GRAPH::Hearing &hearing : plan.hearings[node]) {
    if (hearing.root >= carried().size()) continue;
    const Vector<Port> &outs = plan.nodes[hearing.root].outs;
    const Vector<Vector<AUDIO::PLUGIN::Event>> &given =
      carried()[hearing.root].outs;
    if (hearing.out >= outs.size() || hearing.out >= given.size()) continue;
    for (const AUDIO::PLUGIN::Event &edge : given[hearing.out])
      if (KIND::carries(outs[hearing.out].kind, edge.kind))
        wave.events.push_back(edge);
  }
}
