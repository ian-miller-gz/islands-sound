// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../kind.hpp"
#include "render.cuts.hpp"
#include "render.gather.hpp"

namespace {
using namespace SOUND;

auto onto(RENDER::Wave &wave, const Node &sink, Whole in)
  -> Vector<Vector<AUDIO::PLUGIN::Sample>> & {
  if (in >= wave.ins.size()) return wave.lanes;
  if (sink.seat == Node::PLUGIN && !RENDER::side(sink, in)) return wave.lanes;
  return wave.ins[in];
}

auto heard(RENDER::Wave &wave, const Node &sink, Whole in)
  -> Vector<AUDIO::PLUGIN::Event> * {
  if (sink.seat != Node::ROOT) return &wave.events;
  const Whole lane = in < sink.ins.size() ? sink.ins[in].lane : NONE;
  return lane < wave.outs.size() ? &wave.outs[lane] : nullptr;
}

auto taken(const Node &sink, Whole kind, const AUDIO::PLUGIN::Event &edge)
  -> Flag {
  return KIND::carries(kind, edge.kind) && RENDER::GATHER::admitted(sink, edge);
}

void brought(
  RENDER::Wave &wave, const Node &sink, const Wire &wire, Whole from,
  const RENDER::Pass &pass) {
  if (from == NONE) return;
  const Node &source = GRAPH::played().nodes[from];
  const Whole kind = source.outs[wire.out].kind;
  const RENDER::Wave &given = RENDER::carried()[from];
  if (RENDER::deaf(wave, sink, kind)) return;
  if (kind == KIND::AUDIO) {
    if (RENDER::mute(given, source, sink)) return;
    auto &into = ::onto(wave, sink, wire.in);
    if (source.seat != Node::ROOT)
      return RENDER::GATHER::sum(given.lanes, into, pass.frames);
    if (wire.out < given.pours.size())
      RENDER::GATHER::sum(given.pours[wire.out], into, pass.frames);
    return;
  }
  Vector<AUDIO::PLUGIN::Event> *into = ::heard(wave, sink, wire.in);
  if (into == nullptr) return;
  const Vector<AUDIO::PLUGIN::Event> &edges =
    source.seat == Node::ROOT ? given.outs[wire.out] : given.events;
  for (const AUDIO::PLUGIN::Event &edge : edges)
    if (::taken(sink, kind, edge)) into->push_back(edge);
}

}  // namespace

void SOUND::RENDER::GATHER::wired(
  Wave &wave, Whole node, const Node &sink, const Pass &pass) {
  const GRAPH::Plan &plan = GRAPH::played();
  if (node < plan.feeds.size())
    for (const Whole wire : plan.feeds[node])
      ::brought(wave, sink, plan.wires[wire], plan.sources[wire], pass);
  CUTS::ended(wave, node);
}

auto SOUND::RENDER::GATHER::admitted(
  const Node &sink, const AUDIO::PLUGIN::Event &edge) -> Flag {
  return sink.channel == NONE || edge.channel == AUDIO::PLUGIN::Event::NONE ||
         edge.channel == sink.channel;
}
