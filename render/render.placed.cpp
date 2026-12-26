// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "render.placed.hpp"
#include "render.tapped.hpp"
#include "render.voice.internal.hpp"

namespace {
using namespace SOUND;

auto keyed(const GRAPH::Handed &entry) -> Flag {
  return entry.edge.kind == AUDIO::PLUGIN::Event::NOTE_ON ||
         entry.edge.kind == AUDIO::PLUGIN::Event::NOTE_OFF;
}

auto alike(const GRAPH::Handed &one, const GRAPH::Handed &two) -> Flag {
  return one.out == two.out && one.edge.index == two.edge.index &&
         ::keyed(one) && ::keyed(two);
}

auto lift(const GRAPH::Intake &intake, Whole slot) -> Whole {
  const GRAPH::Handed &entry = intake.handed[slot];
  return RENDER::lift(
    intake.handed, intake.size, [&](const GRAPH::Handed &one) {
      return one.edge.channel == entry.edge.channel && ::alike(one, entry);
    });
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

auto SOUND::RENDER::noted(const AUDIO::PLUGIN::Event &edge, Whole offset)
  -> Whole {
  if (edge.kind == AUDIO::PLUGIN::Event::NOTE_ON)
    ONSET::stamp(ONSET::placed, ONSET::due(VOICE::call.made + offset));
  return offset;
}

auto SOUND::RENDER::placed(
  const GRAPH::Intake &intake, Whole slot, Whole frames) -> Whole {
  const GRAPH::Handed &entry = intake.handed[slot];
  const Whole lift = ::lift(intake, slot);
  if (lift != NONE) return noted(entry.edge, tapped(slot, lift, frames));
  Whole offset = placed(entry.arrived, frames);
  for (Whole at = 0; at < slot; ++at)
    if (::alike(intake.handed[at], entry))
      offset = std::max(offset, placed(intake.handed[at].arrived, frames));
  return noted(entry.edge, offset);
}
