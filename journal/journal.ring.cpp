// SPDX-License-Identifier: AGPL-3.0-or-later
#include "journal.internal.hpp"

namespace {
using namespace SOUND;
using std::memory_order_acquire;
using std::memory_order_relaxed;
using std::memory_order_release;

constexpr Whole ROOM = Whole(32) * RATE * CHANNELS;

constexpr Whole LEAST = 32;

JOURNAL::Ring rings[JOURNAL::FEEDS];

}  // namespace

auto SOUND::JOURNAL::ring(Feed feed) -> Ring & { return ::rings[feed]; }

void SOUND::JOURNAL::sized() {
  for (Ring &ring : ::rings) {
    if (!ring.blocks.empty()) continue;
    ring.samples.assign(::ROOM, 0.0f);
    ring.blocks.assign(::ROOM / CHANNELS / ::LEAST, Block{});
  }
}

auto SOUND::JOURNAL::place(Feed feed, const Block &block) -> Slot {
  Ring &ring = ::rings[feed];
  if (ring.blocks.empty()) return {};
  const Whole opens = ring.filled.load(memory_order_relaxed);
  const Whole ends = opens + block.frames * CHANNELS;
  const Flag full =
    ring.written.load(memory_order_relaxed) -
        ring.read.load(memory_order_acquire) >=
      ring.blocks.size() ||
    ends - ring.freed.load(memory_order_acquire) > ring.samples.size();
  if (full) {
    ring.lost.fetch_add(block.frames, memory_order_relaxed);
    return {};
  }
  Slot slot = {ring.samples.data(), ring.samples.size(), block};
  slot.block.opens = opens;
  return slot;
}

void SOUND::JOURNAL::publish(Feed feed, const Block &block) {
  Ring &ring = ::rings[feed];
  const Whole wrote = ring.written.load(memory_order_relaxed);
  ring.blocks[wrote % ring.blocks.size()] = block;
  ring.filled.store(
    block.opens + block.frames * CHANNELS, memory_order_relaxed);
  ring.counts[block.source % SOURCES].fetch_add(
    block.frames, memory_order_relaxed);
  ring.written.store(wrote + 1, memory_order_release);
}

auto SOUND::JOURNAL::streamed(Whole frames) -> Whole {
  return ::rings[DEVICE].stood.fetch_add(frames);
}

void SOUND::JOURNAL::freed(Ring &ring, const Block &block) {
  ring.freed.store(block.opens + block.frames * CHANNELS, memory_order_release);
  ring.read.fetch_add(1, memory_order_release);
}
