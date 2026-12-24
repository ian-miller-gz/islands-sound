// SPDX-License-Identifier: AGPL-3.0-or-later
#include "graph.internal.hpp"

namespace {
using namespace SOUND;
using GRAPH::Plan;

auto carries(const Plan &plan, Whole wire) -> Flag {
  const Whole from = plan.sources[wire];
  if (from == NONE) return false;
  const Vector<Port> &outs = plan.nodes[from].outs;
  const Whole out = plan.wires[wire].out;
  return out < outs.size() && outs[out].kind == KIND::AUDIO;
}

auto fed(const Plan &plan, const Vector<Whole> &owners, Whole node) -> Whole {
  Whole owner = NONE;
  for (const Whole wire : plan.feeds[node]) {
    if (!::carries(plan, wire)) continue;
    const Whole from = owners[plan.sources[wire]];
    if (from == NONE || (owner != NONE && owner != from)) return NONE;
    owner = from;
  }
  return owner;
}

auto owners(const Plan &plan) -> Vector<Whole> {
  Vector<Whole> owners(plan.nodes.size(), NONE);
  for (Whole node = 0; node < plan.nodes.size(); ++node) {
    const Node &held = plan.nodes[node];
    if (held.seat == Node::ROOT) owners[node] = node;
    if (held.seat != Node::ROOT && !held.claim.empty())
      owners[node] = GRAPH::at(held.claim);
  }
  for (const Whole node : plan.order)
    if (owners[node] == NONE) owners[node] = ::fed(plan, owners, node);
  return owners;
}

struct Leaving {
  Vector<Whole> sinks;
  Whole master = NONE;
};

auto preferred(const Leaving &leaving, Whole sink, Whole stood) -> Whole {
  return stood == NONE || sink == leaving.master ? sink : stood;
}

auto repeated(const Plan &plan, const Leaving &leaving, Whole wire) -> Flag {
  for (Whole before = 0; before < wire; ++before)
    if (
      plan.exits[before].metered &&
      plan.sources[before] == plan.sources[wire] &&
      plan.wires[before].out == plan.wires[wire].out &&
      leaving.sinks[before] == leaving.sinks[wire])
      return true;
  return false;
}

void metered(Plan &plan, const Leaving &leaving) {
  Vector<Whole> mains(plan.nodes.size(), NONE);
  for (Whole wire = 0; wire < plan.wires.size(); ++wire)
    if (plan.exits[wire].root != NONE) {
      Whole &main = mains[plan.exits[wire].root];
      main = ::preferred(leaving, leaving.sinks[wire], main);
    }
  for (Whole wire = 0; wire < plan.wires.size(); ++wire) {
    const Whole root = plan.exits[wire].root;
    if (root == NONE || leaving.sinks[wire] != mains[root]) continue;
    plan.exits[wire].metered = !::repeated(plan, leaving, wire);
  }
}

}  // namespace

void SOUND::GRAPH::staged(Plan &plan) {
  const Vector<Whole> owners = ::owners(plan);
  plan.devices.assign(plan.nodes.size(), NONE);
  plan.exits.assign(plan.wires.size(), {});
  Leaving leaving = {.sinks = Vector<Whole>(plan.wires.size(), NONE)};
  for (Whole node = 0; node < plan.nodes.size(); ++node) {
    if (surfaced(plan.nodes[node])) plan.devices[node] = owners[node];
    if (plan.nodes[node].clock) leaving.master = owners[node];
  }
  for (Whole wire = 0; wire < plan.wires.size(); ++wire) {
    const Whole sink = GRAPH::at(plan.wires[wire].to);
    if (sink == NONE || !::carries(plan, wire)) continue;
    if (plan.nodes[sink].seat == Node::RECORD) continue;
    const Whole from = owners[plan.sources[wire]];
    leaving.sinks[wire] = owners[sink];
    if (from != owners[sink]) plan.exits[wire].root = from;
  }
  ::metered(plan, leaving);
}
