// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <island/audio.hpp>

#include "../graph.hpp"
#include "render.hpp"
#include "render.plan.hpp"
#include "render.voice.hpp"
#include "render.voice.internal.hpp"
#include "../transport.hpp"

namespace SOUND::RENDER::VOICE {
namespace {

Whole voice = AUDIO::OUTPUT::NONE;
Flag loaned = false;

}  // namespace
}  // namespace SOUND::RENDER::VOICE

auto SOUND::RENDER::VOICE::blocks() -> Blocks {
  return {begun.load(), ended.load(), torn.load(), underruns.load()};
}

auto SOUND::RENDER::VOICE::standing() -> Flag {
  return voice != AUDIO::OUTPUT::NONE;
}

auto SOUND::RENDER::VOICE::lent() -> Flag { return loaned; }

void SOUND::RENDER::VOICE::lend(Flag on) { loaned = on; }

void SOUND::RENDER::VOICE::claim() {
  if (standing() || lent()) return;
  RENDER::plan();
  clock = GRAPH::clock();
  if (clock.empty()) return;
  const Node &node = GRAPH::held().nodes[GRAPH::at(clock)];
  width = CHANNELS;
  for (const AUDIO::OUTPUT::Device &row : AUDIO::OUTPUT::GET::devices())
    if (!node.device.empty() && row.name == node.device && row.channels != 0)
      width = std::min(row.channels, AUDIO::LANES);
  lane = std::min(node.lane, width - 1);
  granted = AUDIO::GET::report().granted;
  voice = AUDIO::OUTPUT::create(RATE, width, node.device, pulled, nullptr);
}

void SOUND::RENDER::VOICE::drop() {
  if (voice == AUDIO::OUTPUT::NONE) return;
  AUDIO::OUTPUT::remove(voice);
  voice = AUDIO::OUTPUT::NONE;
  TRANSPORT::detach();
}

auto SOUND::RENDER::VOICE::buffer(Whole frames) -> Status {
  const Flag stood = standing();
  drop();
  const Status status = AUDIO::buffer(frames);
  if (stood) claim();
  return status;
}
