// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "render.internal.hpp"
#include "render.plugged.hpp"

namespace {
using namespace SOUND;

constexpr Whole ROWS = 64;

auto roomy() -> Vector<AUDIO::PLUGIN::Sample *> {
  Vector<AUDIO::PLUGIN::Sample *> held;
  held.reserve(::ROWS);
  return held;
}

Vector<AUDIO::PLUGIN::Sample *> rows = roomy();
Vector<AUDIO::PLUGIN::Event> room(PLUGIN::ROOM);

auto carries(const Vector<Port> &ports, Whole kind) -> Flag {
  for (const Port &port : ports)
    if (port.kind == kind) return true;
  return false;
}

void laid(const Node &held, RENDER::Wave &wave) {
  Whole sides = 0;
  for (Whole in = 0; in < held.ins.size(); ++in)
    sides += RENDER::side(held, in) ? 1 : 0;
  ::rows.resize((1 + sides) * wave.lanes.size());
  Whole row = 0;
  for (Vector<AUDIO::PLUGIN::Sample> &lane : wave.lanes)
    ::rows[row++] = lane.data();
  for (Whole in = 0; in < held.ins.size() && in < wave.ins.size(); ++in)
    if (RENDER::side(held, in))
      for (Vector<AUDIO::PLUGIN::Sample> &lane : wave.ins[in])
        ::rows[row++] = lane.data();
}

void tallied(
  RENDER::Tally &tally, const Vector<AUDIO::PLUGIN::Event> &events,
  Whole from) {
  for (Whole at = from; at < events.size(); ++at) {
    const AUDIO::PLUGIN::Event &event = events[at];
    const Whole row = std::min(event.channel, AUDIO::PLUGIN::Event::CHANNELS);
    ++tally.counts[row];
    if (event.kind == AUDIO::PLUGIN::Event::NOTE_ON)
      tally.loudest[row] = std::max(tally.loudest[row], event.value);
  }
}

void answered(const PLUGIN::Offer &row, void *instance, RENDER::Wave &wave) {
  wave.fed = RENDER::GET::channel(wave.events, wave.fed);
  const Whole said = row.answer(
    instance, wave.events.data(), wave.events.size(), ::room.data(),
    PLUGIN::ROOM);
  wave.events.assign(::room.begin(), ::room.begin() + said);
  RENDER::inherited(wave.fed, wave.events);
}

}  // namespace

void SOUND::RENDER::plugged(Whole node, Whole frames) {
  const Node &held = GRAPH::played().nodes[node];
  const PLUGIN::Offer *row = GRAPH::PLAN::offered(node);
  void *instance = GRAPH::PLAN::instance(node);
  if (row == nullptr) return passed(node);
  if (instance == nullptr) return;
  Wave &wave = carried()[node];
  delivery() += wave.events.size() - wave.restored;
  ::tallied(wave.tally, wave.events, wave.restored);
  if (
    row->surface->render != nullptr &&
    (::carries(held.ins, KIND::AUDIO) || ::carries(held.outs, KIND::AUDIO) ||
     ::carries(held.ins, KIND::NOTES))) {
    ::laid(held, wave);
    row->surface->render(
      instance, ::rows.data(), frames, wave.events.data(), wave.events.size());
  }
  if (row->answer == nullptr || !::carries(held.outs, KIND::NOTES))
    return wave.events.clear();
  ::answered(*row, instance, wave);
}

void SOUND::RENDER::passed(Whole node) {
  const Node &held = GRAPH::played().nodes[node];
  Wave &wave = carried()[node];
  if (!::carries(held.ins, KIND::AUDIO) || !::carries(held.outs, KIND::AUDIO))
    for (Vector<AUDIO::PLUGIN::Sample> &lane : wave.lanes)
      std::fill(lane.begin(), lane.end(), 0.0f);
  if (!::carries(held.outs, KIND::NOTES)) wave.events.clear();
}
