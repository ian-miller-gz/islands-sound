// SPDX-License-Identifier: AGPL-3.0-or-later
#include "render.internal.hpp"
#include "render.plugged.hpp"

namespace {
using namespace SOUND;
using Edge = AUDIO::PLUGIN::Event;
using AUDIO::PLUGIN::Sample;

constexpr Whole ROWS = 64;

template <class Kind>
auto roomy(Whole count) -> Vector<Kind> {
  Vector<Kind> held;
  held.reserve(count);
  return held;
}

auto blocks() -> Vector<Vector<Sample>> {
  Vector<Vector<Sample>> held(::ROWS);
  for (Vector<Sample> &lane : held) lane.reserve(RENDER::BLOCK);
  return held;
}

Vector<Vector<Sample>> copies = blocks();
Vector<Sample *> rows = roomy<Sample *>(::ROWS);
Vector<Edge> kept = roomy<Edge>(RENDER::EVENTS);

void copied(const Vector<Vector<Sample>> &lanes, Whole &row) {
  for (const Vector<Sample> &lane : lanes) {
    if (row >= ::copies.size()) ::copies.emplace_back();
    ::copies[row].assign(lane.begin(), lane.end());
    ++row;
  }
}

auto laid(const Node &held, const RENDER::Wave &wave) -> Whole {
  Whole row = 0;
  ::copied(wave.lanes, row);
  for (Whole in = 0; in < held.ins.size() && in < wave.ins.size(); ++in)
    if (RENDER::side(held, in)) ::copied(wave.ins[in], row);
  ::rows.resize(row);
  for (Whole each = 0; each < row; ++each) ::rows[each] = ::copies[each].data();
  return row;
}

}  // namespace

void SOUND::RENDER::hushed(Whole node, Whole frames) {
  const Node &held = GRAPH::played().nodes[node];
  const PLUGIN::Offer *row = GRAPH::PLAN::offered(node);
  void *instance = GRAPH::PLAN::instance(node);
  const Wave &wave = carried()[node];
  if (row != nullptr && instance != nullptr && row->surface->render != nullptr) {
    ::kept.clear();
    for (const Edge &edge : wave.events)
      if (edge.kind != Edge::NOTE_ON) ::kept.push_back(edge);
    if (::laid(held, wave) != 0)
      row->surface->render(
        instance, ::rows.data(), frames, ::kept.data(), ::kept.size());
  }
  passed(node);
}
