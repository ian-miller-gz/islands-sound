// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdlib>

#include "render.voice.internal.hpp"

namespace SOUND::RENDER::ONSET {
namespace {

Flag quiet = false;

auto loud(const AUDIO::Sample *into, Whole frame) -> Flag {
  const Whole width = VOICE::width;
  for (Whole at = 0; at < width; ++at)
    if (Float(std::abs(Integer(into[frame * width + at]))) > FLOOR * SCALE)
      return true;
  return false;
}

}  // namespace
}  // namespace SOUND::RENDER::ONSET

auto SOUND::RENDER::ONSET::due(Whole frame) -> Whole {
  return VOICE::call.head + (frame + VOICE::granted) * LOAD::NANO / RATE;
}

void SOUND::RENDER::ONSET::stamp(Ring &ring, Whole at) {
  const Whole next = ring.written.load(std::memory_order_relaxed);
  ring.stamps[next % ONSETS] = at;
  ring.written.store(next + 1, std::memory_order_release);
}

void SOUND::RENDER::ONSET::heard(
  const AUDIO::Sample *into, Whole made, Whole run) {
  Whole frame = made;
  while (frame < made + run && !loud(into, frame)) ++frame;
  if (frame == made + run) {
    quiet = true;
    return;
  }
  if (!quiet) return;
  quiet = false;
  stamp(sounded, due(frame));
}

auto SOUND::RENDER::ONSET::taken(Ring &ring) -> Vector<Whole> {
  const Whole last = ring.written.load(std::memory_order_acquire);
  Vector<Whole> stamps;
  ring.read = std::max(ring.read, last > ONSETS ? last - ONSETS : 0);
  for (; ring.read < last; ++ring.read)
    stamps.push_back(ring.stamps[ring.read % ONSETS]);
  return stamps;
}
