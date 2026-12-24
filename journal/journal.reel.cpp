// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "journal.internal.hpp"

namespace {
using namespace SOUND;
using JOURNAL::Block;
using JOURNAL::Reel;
using JOURNAL::Ring;
using JOURNAL::Run;
using Lanes = Vector<Vector<Float>>;

constexpr Whole KEPT = Whole(4) * RATE, GROWN = 2 * KEPT;

auto length(const Lanes &lanes) -> Whole {
  return lanes.empty() ? 0 : lanes[0].size();
}

void laid(Lanes &lanes, Whole opens, const Ring &ring, const Block &block) {
  if (block.at + block.frames <= opens) return;
  const Whole skip = block.at < opens ? opens - block.at : 0;
  const Whole into = block.at + skip - opens;
  lanes.resize(CHANNELS);
  for (Whole channel = 0; channel < CHANNELS; ++channel) {
    Vector<Float> &lane = lanes[channel];
    lane.resize(std::max(lane.size(), into + block.frames - skip), 0.0f);
    const Whole seat = block.opens + channel * block.frames;
    for (Whole frame = skip; frame < block.frames; ++frame)
      lane[into + frame - skip] =
        ring.samples[(seat + frame) % ring.samples.size()];
  }
}

void cut(Lanes &lanes, Whole &opens) {
  const Whole size = ::length(lanes);
  if (size <= ::GROWN) return;
  for (Vector<Float> &lane : lanes)
    lane.erase(lane.begin(), lane.begin() + Integer(size - ::KEPT));
  opens += size - ::KEPT;
}

auto running(Reel &reel, const Block &block) -> Run & {
  Run *last = nullptr;
  for (Run &run : reel.sound.mixed)
    if (run.source == block.source) last = &run;
  const Whole reach = last == nullptr ? 0 : last->at + ::length(last->lanes);
  if (last != nullptr && reel.running && block.at >= reach) return *last;
  if (last != nullptr && !reel.running) {
    if (block.at != reach) *last = {.source = block.source, .at = block.at};
    return *last;
  }
  const Whole at = last == nullptr && reel.running ? reel.at : block.at;
  reel.sound.mixed.push_back({.source = block.source, .at = at});
  return reel.sound.mixed.back();
}

void heard(Reel &reel, const Ring &ring, const Block &block) {
  if (!reel.running && ::length(reel.sound.heard) == 0) reel.from = block.at;
  ::laid(reel.sound.heard, reel.from, ring, block);
  if (!reel.running) ::cut(reel.sound.heard, reel.from);
}

void mixed(Reel &reel, const Ring &ring, const Block &block) {
  const Flag early =
    reel.running && block.at + block.frames <= reel.at &&
    std::ranges::none_of(reel.sound.mixed, [&](const Run &run) {
      return run.source == block.source;
    });
  if (early) return;
  Run &run = ::running(reel, block);
  ::laid(run.lanes, run.at, ring, block);
  if (!reel.running) ::cut(run.lanes, run.at);
}

}  // namespace

void SOUND::JOURNAL::drained(Reel &reel, const Whole (&marks)[FEEDS]) {
  for (const Feed feed : {DEVICE, MIX}) {
    Ring &held = ring(feed);
    while (held.read.load(std::memory_order_relaxed) < marks[feed]) {
      const Whole at = held.read.load(std::memory_order_relaxed);
      const Block block = held.blocks[at % held.blocks.size()];
      feed == DEVICE ? ::heard(reel, held, block) : ::mixed(reel, held, block);
      freed(held, block);
    }
  }
}
