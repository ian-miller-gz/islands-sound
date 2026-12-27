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
Flag wished = false;

}  // namespace
}  // namespace SOUND::RENDER::VOICE

auto SOUND::RENDER::VOICE::blocks() -> Blocks {
  return {begun.load(), ended.load(), torn.load(), underruns.load()};
}

auto SOUND::RENDER::VOICE::standing() -> Flag {
  return voice != AUDIO::OUTPUT::NONE;
}

auto SOUND::RENDER::VOICE::due() -> Flag { return wished; }

auto SOUND::RENDER::VOICE::lent() -> Flag { return loaned; }

void SOUND::RENDER::VOICE::lend(Flag on) { loaned = on; }

void SOUND::RENDER::VOICE::claim() {
  if (standing() || lent()) return;
  RENDER::plan();
  clock = GRAPH::clock();
  if (clock.empty()) return;
  wished = true;
  const Node &node = GRAPH::held().nodes[GRAPH::at(clock)];
  const AUDIO::OUTPUT::Device row = routed(node);
  width = row.channels != 0 ? std::min(row.channels, AUDIO::LANES) : CHANNELS;
  route = {.asked = named(node), .taken = row.name};
  lane = paired(node);
  const AUDIO::Report report = AUDIO::GET::report();
  granted = report.granted;
  ahead = report.rate == 0 ? granted : granted * RATE / report.rate;
  PACE::clear(line);
  voice = AUDIO::OUTPUT::create(RATE, width, row.name, pulled, nullptr);
}

void SOUND::RENDER::VOICE::drop() {
  wished = false;
  if (voice == AUDIO::OUTPUT::NONE) return;
  AUDIO::OUTPUT::remove(voice);
  voice = AUDIO::OUTPUT::NONE;
  TRANSPORT::detach();
}

auto SOUND::RENDER::VOICE::tend() -> Flag {
  if (lent() || !AUDIO::replugged()) return false;
  const Flag stood = due();
  const Flag mute = stood && !standing();
  const Flag moved =
    standing() &&
    routed(GRAPH::held().nodes[GRAPH::at(clock)]).name != route.taken;
  if (!mute && !moved && !GRAPH::returned()) return true;
  drop();
  GRAPH::regain();
  if (stood) claim();
  return true;
}

void SOUND::RENDER::VOICE::prefer(const String &device) {
  if (device == wanted) return;
  wanted = device;
  if (!due()) return;
  drop();
  claim();
}

auto SOUND::RENDER::VOICE::buffer(Whole frames) -> Status {
  const Flag stood = due();
  drop();
  const Status status = AUDIO::buffer(frames);
  if (stood) claim();
  return status;
}

auto SOUND::RENDER::VOICE::system(const String &name) -> Status {
  const Flag stood = due();
  drop();
  const Status status = AUDIO::choose(name);
  GRAPH::regain();
  if (stood) claim();
  return status;
}
