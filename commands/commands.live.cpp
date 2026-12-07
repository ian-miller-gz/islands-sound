// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../control.hpp"
#include "../graph.hpp"
#include "../kind.hpp"
#include "../render.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "../commands.hpp"
#include "commands.export.hpp"
#include "commands.fire.hpp"
#include "commands.hooks.hpp"
#include "commands.wires.hpp"

namespace {
using namespace SOUND;

auto aimed(const String &taking) -> Vector<RENDER::TAP::Aim> {
  Vector<RENDER::TAP::Aim> ins;
  const Whole stood = taking.empty() ? NONE : GRAPH::at(taking);
  if (stood == NONE) return ins;
  const Vector<Port> &ports = GRAPH::held().nodes[stood].ins;
  for (Whole in = 0; in < ports.size(); ++in)
    if (
      ports[in].kind == KIND::AUDIO && GRAPH::joined(taking, Side::IN, in) != 0)
      ins.push_back({taking, in});
  return ins;
}

void tapped() {
  for (const RENDER::TAP::Tapped &block : RENDER::TAP::drained())
    CONTROL::tap(block.at, block.in, block.lanes);
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  const Whole track = CONTROL::driven();
  const String taking =
    track < tracks.size() ? GRAPH::recorder(tracks[track].root) : String();
  RENDER::TAP::aim(::aimed(taking));
}

void turned(const CONTROL::MAP::Turn &turn) {
  const Address &address = turn.address;
  if (GRAPH::vetted(address.node, address.parameter)[0] != '\0') return;
  const AUDIO::PLUGIN::Plug &surface = *GRAPH::offered(address.node)->surface;
  AUDIO::PLUGIN::Control control;
  if (
    surface.control == nullptr ||
    !surface.control(GRAPH::instance(address.node), address.parameter, control))
    return;
  const Float value = CONTROL::MAP::scaled(control, turn.fraction);
  const Float step = CONTROL::MAP::stepped(control, value);
  const Float present = COMMANDS::sounded(address).value;
  if (!CONTROL::MAP::caught(address, value, present, step)) return;
  CONTROL::SCRIPT::release(address);
  GRAPH::hand(address.node, address.parameter, value);
  CONTROL::turn(address, value);
  COMMANDS::overrule(address.node, address.parameter);
}

void route() {
  const Vector<Whole> delivered = COMMANDS::deliver();
  COMMANDS::routes();
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  const Whole track = CONTROL::driven();
  const Vector<CONTROL::Struck> &arrived = CONTROL::arrived();
  if (track < tracks.size() && !tracks[track].root.empty())
    for (Whole at = 0; at < arrived.size(); ++at)
      if (std::ranges::find(delivered, at) == delivered.end())
        GRAPH::hand(tracks[track].root, arrived[at].edge, arrived[at].arrived);
  CONTROL::taken();
  for (const CONTROL::MAP::Turn &turn : CONTROL::MAP::drained()) ::turned(turn);
}

}  // namespace

void SOUND::COMMANDS::tend() {
  GRAPH::listen();
  CONTROL::read();
  CONTROL::hear();
  ::tapped();
  ::route();
  TRANSPORT::tend();
  TRANSPORT::CLICK::tend(RENDER::VOICE::standing());
  const TRANSPORT::Marker marker = TRANSPORT::marker();
  watch(marker.playing);
  const Span cycle = TRANSPORT::cycled(marker.position);
  if (CONTROL::tend(
        {marker.playing && !marker.counting, marker.position, marker.wraps,
         cycle.from, cycle.to, marker.origin}))
    land();
  RENDER::follow();
  EXPORTS::tend();
  fire();
  RENDER::plan();
}
