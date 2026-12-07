// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "render.placed.hpp"
#include "render.voice.internal.hpp"

namespace {
using namespace SOUND;

auto noted(const GRAPH::Handed &entry, Whole offset) -> Whole {
  if (entry.edge.kind == AUDIO::PLUGIN::Event::NOTE_ON)
    RENDER::ONSET::stamp(
      RENDER::ONSET::placed,
      RENDER::ONSET::due(RENDER::VOICE::call.made + offset));
  return offset;
}

}  // namespace

auto SOUND::RENDER::placed(Whole arrived, Whole frames) -> Whole {
  const VOICE::Call &call = VOICE::call;
  if (arrived == NONE || frames == 0 || arrived < call.previous) return 0;
  const Whole since = std::min(arrived - call.previous, LOAD::NANO);
  const Whole offset = since * RATE / LOAD::NANO;
  if (offset < call.made) return 0;
  return std::min(offset - call.made, frames - 1);
}

auto SOUND::RENDER::placed(
  const GRAPH::Handed &entry, Flag tapped, Whole frames) -> Whole {
  if (tapped) return ::noted(entry, frames - 1);
  return ::noted(entry, placed(entry.arrived, frames));
}
