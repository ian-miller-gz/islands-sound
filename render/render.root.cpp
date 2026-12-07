// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../kind.hpp"
#include "render.internal.hpp"
#include "render.live.hpp"
#include "render.placed.hpp"

namespace {
using namespace SOUND;

void broken(
  Vector<AUDIO::PLUGIN::Event> &into, const String &root, Whole out,
  const RENDER::Pass &pass) {
  if (pass.walk.start == NONE || pass.jumped)
    return RENDER::STRUCK::cut(root, out, 0, into);
  if (pass.swapped) RENDER::STRUCK::swapped(root, out, pass.walk.start, into);
}

void handed(
  Vector<AUDIO::PLUGIN::Event> &into, const String &root, Whole out, Whole kind,
  Whole frames) {
  const GRAPH::Intake &intake = GRAPH::PLAN::taken(GRAPH::PLAN::at(root));
  Flag struck[GRAPH::PITCHES] = {};
  for (Whole slot = 0; slot < intake.size; ++slot) {
    const AUDIO::PLUGIN::Event &edge = intake.handed[slot].edge;
    if (intake.handed[slot].out != out || !KIND::carries(kind, edge.kind))
      continue;
    const Flag keyed = edge.index < GRAPH::PITCHES;
    const Flag lifts = edge.kind == AUDIO::PLUGIN::Event::NOTE_OFF;
    const Flag tapped = lifts && keyed && struck[edge.index] && frames > 0;
    if (keyed) struck[edge.index] = edge.kind == AUDIO::PLUGIN::Event::NOTE_ON;
    into.push_back(edge);
    into.back().offset = RENDER::placed(intake.handed[slot], tapped, frames);
    if (lifts) RENDER::STRUCK::lifted(root, out, edge.index);
  }
}

void taped(
  Vector<AUDIO::PLUGIN::Event> &into, const String &root, Whole out, Whole kind,
  const RENDER::Leg &leg) {
  const Whole node = GRAPH::PLAN::at(root);
  for (const AUDIO::PLUGIN::Event &edge : GRAPH::PLAN::developed(node, out)) {
    if (edge.offset < leg.start || edge.offset - leg.start >= leg.frames)
      continue;
    if (!KIND::carries(kind, edge.kind)) continue;
    into.push_back(edge);
    into.back().offset = edge.offset - leg.start + leg.offset;
    RENDER::STRUCK::struck(root, out, edge);
  }
}

auto last(const RENDER::Pass &pass, const RENDER::Leg &leg) -> Whole {
  return pass.frames == 0 ? 0 : std::min(leg.offset, pass.frames - 1);
}

void passed(
  Vector<AUDIO::PLUGIN::Event> &into, const String &root, Whole out,
  const Port &worn, Flag still, const RENDER::Pass &pass) {
  RENDER::Leg legs[RENDER::LEGS];
  const Whole count = RENDER::legs(pass.walk, pass.frames, legs);
  const Flag keyed = KIND::carries(worn.kind, AUDIO::PLUGIN::Event::NOTE_ON);
  ::broken(into, root, out, pass);
  ::handed(into, root, out, worn.kind, pass.frames);
  RENDER::LIVE::give(into, root, out, pass.frames);
  if (still) RENDER::STRUCK::cut(root, out, 0, into);
  for (Whole leg = 0; leg < count && !still; ++leg) {
    const Whole at = ::last(pass, legs[leg]);
    if (leg != 0) RENDER::STRUCK::cut(root, out, at, into);
    if (keyed && (leg != 0 || pass.jumped))
      RENDER::STRUCK::chased(root, out, legs[leg].start, at, into);
    ::taped(into, root, out, worn.kind, legs[leg]);
  }
  RENDER::ordered(into);
}

}  // namespace

void SOUND::RENDER::rooted(Whole node, const Pass &pass) {
  const Node &held = GRAPH::played().nodes[node];
  Wave &wave = carried()[node];
  wave.outs.resize(held.outs.size());
  for (Vector<AUDIO::PLUGIN::Event> &out : wave.outs) out.clear();
  if (held.quiet) return;
  for (Whole out = 0; out < held.outs.size(); ++out) {
    if (wave.rest.whole)
      STRUCK::cut(held.name, out, 0, wave.outs[out]);
    else
      ::passed(
        wave.outs[out], held.name, out, held.outs[out], still(wave, held, out),
        pass);
    stamped(wave.outs[out], held.outs[out]);
  }
}
