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

auto keyed(const GRAPH::Handed &entry) -> Flag {
  return entry.edge.kind == AUDIO::PLUGIN::Event::NOTE_ON ||
         entry.edge.kind == AUDIO::PLUGIN::Event::NOTE_OFF;
}

auto alike(const GRAPH::Handed &one, const GRAPH::Handed &two) -> Flag {
  return one.out == two.out && one.edge.index == two.edge.index &&
         ::keyed(one) && ::keyed(two);
}

auto tapped(const GRAPH::Intake &intake, Whole slot) -> Flag {
  const GRAPH::Handed &lift = intake.handed[slot];
  if (lift.edge.kind != AUDIO::PLUGIN::Event::NOTE_OFF) return false;
  const auto strikes = [&](const GRAPH::Handed &one) {
    return one.edge.kind == AUDIO::PLUGIN::Event::NOTE_ON &&
           one.edge.channel == lift.edge.channel && ::alike(one, lift);
  };
  const GRAPH::Handed *end = intake.handed + intake.size;
  return std::any_of(intake.handed, &lift, strikes) &&
         std::none_of(&lift, end, strikes);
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

auto SOUND::RENDER::placed(
  const GRAPH::Intake &intake, Whole slot, Whole frames) -> Whole {
  const GRAPH::Handed &entry = intake.handed[slot];
  if (frames > 0 && ::tapped(intake, slot)) return frames - 1;
  Whole offset = placed(entry.arrived, frames);
  for (Whole at = 0; at < slot; ++at)
    if (::alike(intake.handed[at], entry))
      offset = std::max(offset, placed(intake.handed[at].arrived, frames));
  return ::noted(entry, offset);
}
