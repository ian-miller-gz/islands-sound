// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "journal.hpp"

namespace SOUND::JOURNAL {

struct Block {
  Whole source = 0, at = 0, frames = 0, opens = 0;
};

struct Slot {
  Float *samples = nullptr;
  Whole size = 0;
  Block block;
};

auto place(Feed feed, const Block &block) -> Slot;

void publish(Feed feed, const Block &block);

auto streamed(Whole frames) -> Whole;

template <typename Read>
void push(Feed feed, Whole source, Whole at, Whole frames, Read read) {
  const Slot slot = place(feed, {source, at, frames});
  if (slot.samples == nullptr) return;
  Whole seat = slot.block.opens;
  for (Whole channel = 0; channel < CHANNELS; ++channel)
    for (Whole frame = 0; frame < frames; ++frame)
      slot.samples[seat++ % slot.size] = read(channel, frame);
  publish(feed, slot.block);
}

template <typename Read>
auto push(Whole frames, Read read) -> Whole {
  const Whole at = streamed(frames);
  push(DEVICE, 0, at, frames, read);
  return at;
}

}  // namespace SOUND::JOURNAL
