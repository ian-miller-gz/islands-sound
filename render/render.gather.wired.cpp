// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../kind.hpp"
#include "render.cuts.hpp"
#include "render.gather.hpp"
#include "render.stage.hpp"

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

void sounded(
  RENDER::Wave &wave, const Node &sink, Whole row, const RENDER::Pass &pass) {
  const GRAPH::Plan &plan = GRAPH::played();
  const Wire &wire = plan.wires[row];
  const Node &source = plan.nodes[plan.sources[row]];
  const RENDER::Wave &given = RENDER::carried()[plan.sources[row]];
  if (RENDER::mute(given, source, sink)) return;
  const Flag rooted = source.seat == Node::ROOT;
  if (rooted && wire.out >= given.pours.size()) return;
  auto &from = rooted ? given.pours[wire.out] : given.lanes;
  auto &into = ::onto(wave, sink, wire.in);
  if (plan.exits[row].root != NONE)
    return RENDER::STAGE::left(plan.exits[row], from, into, pass.frames);
  RENDER::GATHER::sum(from, into, pass.frames);
}

void brought(
  RENDER::Wave &wave, const Node &sink, Whole row, const RENDER::Pass &pass) {
  const Whole from = GRAPH::played().sources[row];
  if (from == NONE) return;
  const Wire &wire = GRAPH::played().wires[row];
  const Node &source = GRAPH::played().nodes[from];
  const Whole kind = source.outs[wire.out].kind;
  const RENDER::Wave &given = RENDER::carried()[from];
  if (RENDER::deaf(wave, sink, kind)) return;
  if (kind == KIND::AUDIO) return ::sounded(wave, sink, row, pass);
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
    for (const Whole wire : plan.feeds[node]) ::brought(wave, sink, wire, pass);
  CUTS::ended(wave, node);
}

auto SOUND::RENDER::GATHER::admitted(
  const Node &sink, const AUDIO::PLUGIN::Event &edge) -> Flag {
  return sink.channel == NONE || edge.channel == AUDIO::PLUGIN::Event::NONE ||
         edge.channel == sink.channel;
}
