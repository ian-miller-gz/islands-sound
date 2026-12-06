// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../kind.hpp"
#include "render.internal.hpp"

namespace {
using namespace SOUND;
using Lanes = Vector<Vector<AUDIO::PLUGIN::Sample>>;

void played(Lanes &into, Whole node, Whole out, const RENDER::Pass &pass) {
  const Vector<Vector<Float>> &laid = GRAPH::PLAN::laid(node, out);
  RENDER::Leg legs[RENDER::LEGS];
  const Whole count = RENDER::legs(pass.walk, pass.frames, legs);
  for (Whole leg = 0; leg < count; ++leg)
    for (Whole channel = 0; channel < into.size() && channel < laid.size();
         ++channel)
      for (Whole frame = 0; frame < legs[leg].frames &&
                            legs[leg].start + frame < laid[channel].size();
           ++frame)
        into[channel][legs[leg].offset + frame] +=
          laid[channel][legs[leg].start + frame] *
          RENDER::WRAP::gain(pass, legs[leg].start, frame, leg != 0);
}

void sum(const Lanes &from, Lanes &into, Whole frames) {
  for (Whole channel = 0; channel < into.size() && channel < from.size();
       ++channel)
    for (Whole frame = 0; frame < frames; ++frame)
      into[channel][frame] += from[channel][frame];
}

auto hushed(const Lanes &sized) -> const Lanes & {
  static Lanes silent;
  silent.resize(sized.size());
  for (Whole lane = 0; lane < sized.size(); ++lane)
    silent[lane].assign(sized[lane].size(), 0.0f);
  return silent;
}

}  // namespace

void SOUND::RENDER::pour(Wave &wave, Whole node, const Pass &pass) {
  const Node &held = GRAPH::played().nodes[node];
  wave.pours.resize(held.outs.size());
  for (Whole out = 0; out < held.outs.size(); ++out) {
    Lanes &into = wave.pours[out];
    into.resize(CHANNELS);
    for (Vector<AUDIO::PLUGIN::Sample> &lane : into)
      lane.assign(pass.frames, 0.0f);
    if (held.outs[out].kind != KIND::AUDIO) continue;
    if (!still(wave, held, out)) ::played(into, node, out, pass);
    for (Whole in = 0; in < held.ins.size() && in < wave.ins.size(); ++in)
      if (held.ins[in].lane == out) ::sum(wave.ins[in], into, pass.frames);
  }
}

auto SOUND::RENDER::poured(const String &root, Whole out)
  -> const Vector<Vector<AUDIO::PLUGIN::Sample>> & {
  static const Lanes nothing;
  const Whole stood = GRAPH::PLAN::at(root);
  if (stood >= carried().size() || out >= carried()[stood].pours.size())
    return nothing;
  if (carried()[stood].rest.whole) return ::hushed(carried()[stood].pours[out]);
  return carried()[stood].pours[out];
}
