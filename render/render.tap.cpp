// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <threads.hpp>

#include "../journal.hpp"
#include "render.internal.hpp"

namespace SOUND::RENDER::TAP {
namespace {
using std::memory_order_acquire;
using std::memory_order_relaxed;
using std::memory_order_release;

Vector<Aim> sides[2];
THREADS::Shared<Whole> face{0};
THREADS::Shared<Whole> taken{0};
Whole counts[2] = {0, 0};
Whole counted = 0;
Whole reading = 0;
Vector<Aim> aimed;

void laid(const Aim &aim, const Leg &leg) {
  const Vector<Vector<AUDIO::PLUGIN::Sample>> &lanes = landed(aim.node, aim.in);
  JOURNAL::push(
    JOURNAL::Feed::MIX, aim.source, leg.start, leg.frames,
    [&](Whole channel, Whole frame) {
      return channel < lanes.size() ? Float(lanes[channel][leg.offset + frame])
                                    : 0.0f;
    });
}

}  // namespace
}  // namespace SOUND::RENDER::TAP

void SOUND::RENDER::TAP::aim(const Vector<Aim> &ins) {
  if (ins == aimed) return;
  if (taken.load(memory_order_acquire) != counted) return;
  if (!ins.empty()) JOURNAL::stand();
  const Whole writing = 1 - face.load(memory_order_relaxed);
  sides[writing] = ins;
  counts[writing] = ++counted;
  face.store(writing, memory_order_release);
  aimed = ins;
}

void SOUND::RENDER::TAP::adopt() {
  const Whole live = face.load(memory_order_acquire);
  reading = live;
  taken.store(counts[live], memory_order_release);
}

void SOUND::RENDER::TAP::fed(const Walk &walk, Whole frames) {
  Leg legs[LEGS];
  const Whole count = RENDER::legs(walk, frames, legs);
  for (const Aim &aim : sides[reading])
    for (Whole leg = 0; leg < count; ++leg) laid(aim, legs[leg]);
}
