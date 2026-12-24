// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../stage.hpp"
#include "render.stage.hpp"

namespace {
using namespace SOUND;
using Lanes = Vector<Vector<AUDIO::PLUGIN::Sample>>;

void summed(const Lanes &from, const Lanes &gains, Lanes &into, Whole frames) {
  for (Whole channel = 0; channel < into.size() && channel < from.size();
       ++channel)
    for (Whole frame = 0; frame < frames; ++frame)
      into[channel][frame] += from[channel][frame] * gains[channel][frame];
}

void brought(
  const RENDER::Wave &root, const Lanes &from, Lanes &into, Whole frames) {
  if (root.turned) return ::summed(from, root.gains, into, frames);
  for (Whole channel = 0; channel < into.size() && channel < from.size();
       ++channel)
    for (Whole frame = 0; frame < frames; ++frame)
      into[channel][frame] += from[channel][frame];
}

auto loudest(const Vector<Float> &lane, Whole frames) -> Float {
  Float peak = 0.0f;
  for (Whole frame = 0; frame < frames; ++frame)
    peak = std::max(peak, std::abs(lane[frame]));
  return peak;
}

}  // namespace

void SOUND::RENDER::STAGE::opened(const Pass &pass) {
  const GRAPH::Plan &plan = GRAPH::played();
  for (Whole node = 0; node < plan.nodes.size(); ++node) {
    if (plan.nodes[node].seat != Node::ROOT) continue;
    Wave &wave = carried()[node];
    wave.events.clear();
    own(wave, node, pass);
    ordered(wave.events);
    for (Vector<Float> &lane : wave.sent) lane.assign(pass.frames, 0.0f);
    wave.turned = SOUND::STAGE::walked(
      GRAPH::PLAN::instance(node), wave.events, wave.gains, pass.frames);
  }
}

void SOUND::RENDER::STAGE::closed(Whole frames) {
  const GRAPH::Plan &plan = GRAPH::played();
  for (Whole node = 0; node < plan.nodes.size(); ++node) {
    if (plan.nodes[node].seat != Node::ROOT) continue;
    const Vector<Vector<Float>> &sent = carried()[node].sent;
    if (sent.size() < CHANNELS) continue;
    SOUND::STAGE::noted(
      GRAPH::PLAN::instance(node),
      {::loudest(sent[0], frames), ::loudest(sent[1], frames)});
  }
}

void SOUND::RENDER::STAGE::left(
  const GRAPH::Exit &exit, const Vector<Vector<AUDIO::PLUGIN::Sample>> &from,
  Vector<Vector<AUDIO::PLUGIN::Sample>> &into, Whole frames) {
  Wave &root = carried()[exit.root];
  ::brought(root, from, into, frames);
  if (exit.metered) ::brought(root, from, root.sent, frames);
}

void SOUND::RENDER::STAGE::played(Wave &wave, Whole node, Whole frames) {
  const GRAPH::Plan &plan = GRAPH::played();
  const Whole owner = node < plan.devices.size() ? plan.devices[node] : NONE;
  if (owner == NONE) return;
  Wave &root = carried()[owner];
  if (root.turned)
    for (Whole channel = 0; channel < wave.lanes.size(); ++channel)
      for (Whole frame = 0; frame < frames; ++frame)
        wave.lanes[channel][frame] *= root.gains[channel][frame];
  for (Whole channel = 0;
       channel < wave.lanes.size() && channel < root.sent.size(); ++channel)
    for (Whole frame = 0; frame < frames; ++frame)
      root.sent[channel][frame] += wave.lanes[channel][frame];
}

auto SOUND::RENDER::staged(const String &root)
  -> const Vector<Vector<Float>> & {
  static const Lanes nothing;
  const Whole stood = GRAPH::PLAN::at(root);
  if (stood >= carried().size() || !carried()[stood].turned) return nothing;
  return carried()[stood].gains;
}
