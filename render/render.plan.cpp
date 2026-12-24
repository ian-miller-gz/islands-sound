// SPDX-License-Identifier: AGPL-3.0-or-later
#include "render.internal.hpp"
#include "render.plan.hpp"
#include "render.voice.hpp"

namespace {
using namespace SOUND;

Vector<RENDER::Wave> waves[GRAPH::PLAN::SIDES];

void reserved(Vector<Vector<AUDIO::PLUGIN::Sample>> &lanes) {
  lanes.resize(CHANNELS);
  for (Vector<AUDIO::PLUGIN::Sample> &lane : lanes) lane.reserve(RENDER::BLOCK);
}

void sized(RENDER::Wave &wave, const Node &node) {
  ::reserved(wave.lanes);
  wave.ins.resize(RENDER::kept(node));
  for (Vector<Vector<AUDIO::PLUGIN::Sample>> &in : wave.ins) ::reserved(in);
  wave.events.reserve(RENDER::EVENTS);
  wave.outs.resize(node.outs.size());
  for (Vector<AUDIO::PLUGIN::Event> &out : wave.outs)
    out.reserve(RENDER::EVENTS);
  wave.pours.resize(node.seat == Node::ROOT ? node.outs.size() : 0);
  for (Vector<Vector<AUDIO::PLUGIN::Sample>> &pour : wave.pours)
    ::reserved(pour);
  if (node.seat != Node::ROOT) return;
  ::reserved(wave.gains);
  ::reserved(wave.sent);
}

}  // namespace

auto SOUND::RENDER::carried() -> Vector<Wave> & {
  return ::waves[GRAPH::PLAN::side()];
}

auto SOUND::RENDER::kept(const Node &node) -> Whole {
  if (node.seat != Node::PLUGIN) return node.ins.size();
  for (Whole in = 0; in < node.ins.size(); ++in)
    if (side(node, in)) return node.ins.size();
  return 0;
}

void SOUND::RENDER::plan() {
  const Flag alone = !VOICE::standing() && !VOICE::lent();
  if (alone) GRAPH::PLAN::adopt();
  if (HUSH::drifted()) GRAPH::PLAN::owe();
  const Whole spare = GRAPH::PLAN::spare();
  if (spare == NONE) return;
  const Vector<Node> &nodes = GRAPH::held().nodes;
  const Vector<HUSH::Rest> rests = HUSH::stated();
  ::waves[spare].resize(nodes.size());
  for (Whole node = 0; node < nodes.size(); ++node) {
    ::sized(::waves[spare][node], nodes[node]);
    ::waves[spare][node].rest = rests[node];
  }
  HUSH::carried(rests);
  GRAPH::plan(order(), ordered());
  if (alone) GRAPH::PLAN::adopt();
}

void SOUND::RENDER::TALLY::clear() {
  for (Vector<Wave> &side : ::waves)
    for (Wave &wave : side) wave.tally = {};
}

auto SOUND::RENDER::GET::tally(const String &node) -> Tally {
  const Whole stood = GRAPH::PLAN::at(node);
  return stood < carried().size() ? carried()[stood].tally : Tally{};
}
