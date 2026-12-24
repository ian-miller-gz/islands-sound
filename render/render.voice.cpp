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
String wanted;

auto routed(const Node &node) -> AUDIO::OUTPUT::Device {
  const String &name = node.device.empty() ? wanted : node.device;
  if (!name.empty())
    for (const AUDIO::OUTPUT::Device &row : AUDIO::OUTPUT::GET::devices())
      if (row.name == name) return row;
  return {.name = node.device};
}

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
  const AUDIO::OUTPUT::Device row = routed(node);
  width = row.channels != 0 ? std::min(row.channels, AUDIO::LANES) : CHANNELS;
  lane = std::min(node.lane, width - 1);
  const AUDIO::Report report = AUDIO::GET::report();
  granted = report.granted;
  ahead = report.rate == 0 ? granted : granted * RATE / report.rate;
  PACE::clear(line);
  voice = AUDIO::OUTPUT::create(RATE, width, row.name, pulled, nullptr);
}

void SOUND::RENDER::VOICE::drop() {
  if (voice == AUDIO::OUTPUT::NONE) return;
  AUDIO::OUTPUT::remove(voice);
  voice = AUDIO::OUTPUT::NONE;
  TRANSPORT::detach();
}

void SOUND::RENDER::VOICE::prefer(const String &device) {
  if (device == wanted) return;
  wanted = device;
  if (!standing()) return;
  drop();
  claim();
}

auto SOUND::RENDER::VOICE::buffer(Whole frames) -> Status {
  const Flag stood = standing();
  drop();
  const Status status = AUDIO::buffer(frames);
  if (stood) claim();
  return status;
}
