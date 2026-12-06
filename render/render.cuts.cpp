// SPDX-License-Identifier: AGPL-3.0-or-later
#include "render.cuts.hpp"
#include "render.gather.hpp"

namespace {
using namespace SOUND;

struct Slot {
  Whole node = NONE;
  Whole channel = NONE;
  Flag pitches[GRAPH::PITCHES] = {};
};

Slot slots[RENDER::CUTS::ROOM];
Whole count = 0;
Whole stamp = NONE;
Whole lost = 0;

void staged(Whole node, const GRAPH::Cut &cut) {
  if (::count >= RENDER::CUTS::ROOM) {
    ++::lost;
    return;
  }
  Slot &slot = ::slots[::count++];
  slot.node = node;
  slot.channel = cut.channel;
  for (Whole pitch = 0; pitch < GRAPH::PITCHES; ++pitch)
    slot.pitches[pitch] = RENDER::STRUCK::held(cut.root, cut.out, pitch);
}

void ended(
  const Slot &slot, const Node &sink, Vector<AUDIO::PLUGIN::Event> &into) {
  for (Whole pitch = 0; pitch < GRAPH::PITCHES; ++pitch) {
    if (!slot.pitches[pitch]) continue;
    const AUDIO::PLUGIN::Event off = {
      .kind = AUDIO::PLUGIN::Event::NOTE_OFF,
      .index = pitch,
      .channel = slot.channel};
    if (RENDER::GATHER::admitted(sink, off)) into.push_back(off);
  }
}

}  // namespace

void SOUND::RENDER::CUTS::owed() {
  ::count = 0;
  const Whole adopted = GRAPH::PLAN::adopted();
  if (adopted == ::stamp) return;
  ::stamp = adopted;
  const Vector<Vector<GRAPH::Cut>> &cuts = GRAPH::played().cuts;
  for (Whole node = 0; node < cuts.size(); ++node)
    for (const GRAPH::Cut &cut : cuts[node]) ::staged(node, cut);
}

void SOUND::RENDER::CUTS::ended(Wave &wave, Whole node) {
  const Node &sink = GRAPH::played().nodes[node];
  for (Whole slot = 0; slot < ::count; ++slot)
    if (::slots[slot].node == node) ::ended(::slots[slot], sink, wave.events);
}

auto SOUND::RENDER::CUTS::GET::dropped() -> Whole { return ::lost; }
