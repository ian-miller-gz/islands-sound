// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../control.hpp"
#include "../diagnosis.hpp"
#include "../graph.hpp"
#include "../render.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "../commands.hpp"
#include "commands.export.hpp"
#include "commands.fire.hpp"
#include "commands.hooks.hpp"
#include "commands.left.hpp"
#include "commands.live.hpp"
#include "commands.measure.hpp"
#include "commands.wires.hpp"

namespace {
using namespace SOUND;

void turned(const CONTROL::MAP::Turn &turn) {
  const Address &address = turn.address;
  if (GRAPH::vetted(address.node, address.parameter)[0] != '\0') return;
  AUDIO::PLUGIN::Control control;
  if (!GRAPH::INSTANCE::described(address.node, address.parameter, control))
    return;
  const Float value = CONTROL::MAP::scaled(control, turn.fraction);
  const Float step = CONTROL::MAP::stepped(control, value);
  const Float present = COMMANDS::sounded(address).value;
  const Flag caught = CONTROL::MAP::caught(address, value, present, step);
  if (!caught || RENDER::VOICE::lent()) return;
  CONTROL::SCRIPT::release(address);
  if (COMMANDS::played(
        address.node, address.parameter, value, CONTROL::Hand::RESTS))
    return;
  GRAPH::hand(address.node, address.parameter, value);
  CONTROL::turn(address, value);
  COMMANDS::overrule(address.node, address.parameter);
}

void route() {
  if (!RENDER::VOICE::lent()) COMMANDS::LIVE::loose(COMMANDS::deliver());
  COMMANDS::LIVE::taken();
  CONTROL::taken();
  for (const CONTROL::MAP::Turn &turn : CONTROL::MAP::drained()) ::turned(turn);
}

void held() {
  const TIMELINE::DERIVE::Deferred deferred;
  COMMANDS::AWAIT::tend();
  COMMANDS::EXPORTS::tend();
  DIAGNOSIS::tend();
}

}  // namespace

void SOUND::COMMANDS::tend() {
  GRAPH::listen();
  CONTROL::read();
  LIVE::seated();
  ::route();
  TRANSPORT::tend();
  TRANSPORT::CLICK::tend(RENDER::VOICE::standing());
  const TRANSPORT::Marker marker = TRANSPORT::marker();
  watch(marker.playing);
  const Span cycle = TRANSPORT::cycled(marker.position);
  const RENDER::VOICE::Sight sight = RENDER::VOICE::sight(marker.made);
  if (CONTROL::tend(
        {marker.playing && !marker.counting, marker.position, marker.wraps,
         cycle.from, cycle.to, marker.origin, RENDER::VOICE::standing(),
         sight.instant, sight.lag}))
    land();
  LIVE::loosed();
  LEFT::tend();
  RENDER::follow();
  ::held();
  SING::tend();
  MEASURE::tend();
  fire();
  routes();
  RENDER::plan();
}
