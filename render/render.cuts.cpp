// SPDX-License-Identifier: AGPL-3.0-or-later
#include "render.cuts.hpp"
#include "render.gather.hpp"
#include "render.rails.hpp"

namespace {
using namespace SOUND;

struct Slot {
  Whole node = NONE;
  Whole lane = NONE;
  RENDER::STRUCK::Rail::Notes notes;
};

Slot slots[RENDER::CUTS::ROOM];
Whole count = 0;
Whole stamp = NONE;

auto left(const Node &sink, const GRAPH::Cut &cut)
  -> RENDER::STRUCK::Rail::Notes {
  const Flag plugged = cut.root.empty();
  const RENDER::STRUCK::Rail *fed =
    RENDER::STRUCK::found(plugged ? sink.outs[cut.lane].number : cut.number);
  if (fed == nullptr) return {};
  RENDER::STRUCK::Rail::Notes notes = fed->sounds;
  for (Whole pitch = 0; plugged && pitch < GRAPH::PITCHES; ++pitch)
    if (fed->held[pitch])
      RENDER::STRUCK::counted(notes, sink.outs[cut.lane].channel, pitch, false);
  return notes;
}

void staged(Whole node, const GRAPH::Cut &cut) {
  if (::count >= RENDER::CUTS::ROOM) return;
  ::slots[::count++] = {
    node, cut.lane, ::left(GRAPH::played().nodes[node], cut)};
}

void ended(
  const Slot &slot, const Node &sink, Vector<AUDIO::PLUGIN::Event> &into) {
  RENDER::STRUCK::ended(slot.notes, [&](const AUDIO::PLUGIN::Event &off) {
    if (RENDER::GATHER::admitted(sink, off))
      into.insert(slot.lane == NONE ? into.end() : into.begin(), off);
  });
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
  for (Whole at = 0; at < ::count; ++at) {
    const Slot &slot = ::slots[at];
    if (slot.node != node) continue;
    if (slot.lane == NONE) ::ended(slot, sink, wave.events);
    if (slot.lane < wave.outs.size() && !wave.rest.whole)
      ::ended(slot, sink, wave.outs[slot.lane]);
  }
}
