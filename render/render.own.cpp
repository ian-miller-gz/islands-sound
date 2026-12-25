// SPDX-License-Identifier: AGPL-3.0-or-later
#include "render.internal.hpp"
#include "render.live.hpp"
#include "render.placed.hpp"

namespace {
using namespace SOUND;

void handed(RENDER::Wave &wave, const GRAPH::Intake &intake, Whole frames) {
  for (Whole slot = 0; slot < intake.size; ++slot) {
    if (intake.handed[slot].out != NONE) continue;
    wave.events.push_back(intake.handed[slot].edge);
    wave.events.back().offset = RENDER::placed(intake, slot, frames);
  }
}

void restored(RENDER::Wave &wave, Whole node) {
  Vector<AUDIO::PLUGIN::Event> *stood = GRAPH::PLAN::stood(node);
  wave.restored = stood == nullptr ? 0 : stood->size();
  if (wave.restored == 0) return;
  for (const AUDIO::PLUGIN::Event &turn : *stood) wave.events.push_back(turn);
  stood->clear();
}

}  // namespace

void SOUND::RENDER::own(Wave &wave, Whole node, const Pass &pass) {
  ::restored(wave, node);
  told(wave, node, pass);
  Leg legs[LEGS];
  const Whole count = RENDER::legs(pass.walk, pass.frames, legs);
  for (Whole leg = 0; leg < count; ++leg)
    for (const AUDIO::PLUGIN::Event &turn : GRAPH::PLAN::dialled(node))
      if (
        turn.offset >= legs[leg].start &&
        turn.offset - legs[leg].start < legs[leg].frames) {
        wave.events.push_back(turn);
        wave.events.back().offset =
          turn.offset - legs[leg].start + legs[leg].offset;
      }
  ::handed(wave, GRAPH::PLAN::taken(node), pass.frames);
  LIVE::give(wave.events, node, pass.frames);
}
