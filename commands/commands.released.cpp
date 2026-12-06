// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../control.hpp"
#include "../graph.hpp"
#include "../render.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "commands.sounding.hpp"

namespace {
using namespace SOUND;

auto instant() -> Whole {
  const TRANSPORT::Marker marker = TRANSPORT::marker();
  return marker.playing ? marker.position : TRANSPORT::mark();
}

void handed(const Address &address) {
  const TIMELINE::Governed governed = RENDER::governed(address, ::instant());
  const Float memory = CONTROL::resting(
    address, GRAPH::remembered(address.node, address.parameter));
  const CONTROL::Sounded sounded = CONTROL::sounding(
    address,
    {.governed = governed.stated, .curve = governed.value, .memory = memory});
  GRAPH::hand(address.node, address.parameter, sounded.value);
}

}  // namespace

void SOUND::COMMANDS::released() {
  for (const Address &address : CONTROL::SCRIPT::release()) ::handed(address);
}

void SOUND::COMMANDS::released(const Address &address) {
  CONTROL::SCRIPT::release(address);
  ::handed(address);
}
