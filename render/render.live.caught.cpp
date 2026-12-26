// SPDX-License-Identifier: AGPL-3.0-or-later
#include "render.live.hpp"

namespace {
using namespace SOUND;

constexpr Whole RING = 256;

Whole dropped = 0;

Whole drawn = 0;

}  // namespace

void SOUND::RENDER::LIVE::caught(
  const GRAPH::ROUTES::Table &table, Whole drained, Whole frames) {
  ::drawn += drained;
  if (drained == ROOM) return;
  const Whole now = MIDI::GET::dropped();
  if (::drawn >= RING && now > ::dropped) ended(table, frames);
  ::drawn = 0;
  ::dropped = now;
}
