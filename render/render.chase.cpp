// SPDX-License-Identifier: AGPL-3.0-or-later
#include "render.internal.hpp"

void SOUND::RENDER::STRUCK::chased(
  const String &root, Whole out, Whole start, Whole at,
  Vector<AUDIO::PLUGIN::Event> &into) {
  using AUDIO::PLUGIN::Event;
  Flag open[GRAPH::PITCHES] = {};
  Float weight[GRAPH::PITCHES] = {};
  const Whole node = GRAPH::PLAN::at(root);
  for (const Event &edge : GRAPH::PLAN::developed(node, out)) {
    if (edge.offset > start) break;
    if (edge.index >= GRAPH::PITCHES || edge.kind > Event::NOTE_OFF) continue;
    if (edge.offset == start && edge.kind == Event::NOTE_ON) continue;
    open[edge.index] = edge.kind == Event::NOTE_ON;
    if (open[edge.index]) weight[edge.index] = edge.value;
  }
  for (Whole pitch = 0; pitch < GRAPH::PITCHES; ++pitch) {
    if (!open[pitch]) continue;
    const Event strike = {Event::NOTE_ON, at, pitch, weight[pitch]};
    into.push_back(strike);
    struck(root, out, strike);
  }
}
