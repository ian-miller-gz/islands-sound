// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../kind.hpp"
#include "render.gather.hpp"
#include "render.plan.hpp"
#include "render.stage.hpp"

namespace {
using namespace SOUND;

void silence(Vector<Vector<AUDIO::PLUGIN::Sample>> &lanes, Whole frames) {
  lanes.resize(CHANNELS);
  for (Vector<AUDIO::PLUGIN::Sample> &lane : lanes) lane.assign(frames, 0.0f);
}

void apart(
  Vector<Vector<Vector<AUDIO::PLUGIN::Sample>>> &ins, Whole count,
  Whole frames) {
  ins.resize(count);
  for (Vector<Vector<AUDIO::PLUGIN::Sample>> &in : ins) ::silence(in, frames);
}

}  // namespace

void SOUND::RENDER::GATHER::sum(
  const Vector<Vector<AUDIO::PLUGIN::Sample>> &from,
  Vector<Vector<AUDIO::PLUGIN::Sample>> &into, Whole frames) {
  for (Whole channel = 0; channel < into.size() && channel < from.size();
       ++channel)
    for (Whole frame = 0; frame < frames; ++frame)
      into[channel][frame] += from[channel][frame];
}

auto SOUND::RENDER::side(const Node &node, Whole in) -> Flag {
  if (node.seat != Node::PLUGIN || in >= node.ins.size()) return false;
  if (node.ins[in].kind != KIND::AUDIO) return false;
  for (Whole before = 0; before < in; ++before)
    if (node.ins[before].kind == KIND::AUDIO) return true;
  return false;
}

void SOUND::RENDER::gather(Whole node, const Pass &pass) {
  const Node &held = GRAPH::played().nodes[node];
  Wave &wave = carried()[node];
  ::silence(wave.lanes, pass.frames);
  ::apart(wave.ins, kept(held), pass.frames);
  if (held.seat == Node::ROOT) rooted(node, pass);
  if (held.quiet && held.seat == Node::ROOT) return wave.pours.clear();
  if (held.seat != Node::ROOT) {
    wave.events.clear();
    own(wave, node, pass);
  }
  GATHER::wired(wave, node, held, pass);
  GATHER::heard(wave, node);
  STAGE::played(wave, node, pass.frames);
  ordered(wave.events);
  if (held.seat != Node::ROOT) return;
  for (Whole out = 0; out < wave.outs.size(); ++out) {
    ordered(wave.outs[out]);
    STRUCK::sounded(held.name, out, wave.outs[out]);
  }
  for (const Vector<Vector<AUDIO::PLUGIN::Sample>> &in : wave.ins)
    GATHER::sum(in, wave.lanes, pass.frames);
  pour(wave, node, pass);
}
