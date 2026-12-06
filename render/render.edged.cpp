// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../kind.hpp"
#include "../transport.hpp"
#include "render.governs.hpp"
#include "render.internal.hpp"

auto SOUND::RENDER::edged(const TIMELINE::Sent &edge, Whole at)
  -> AUDIO::PLUGIN::Event {
  if (edge.kind == KIND::CONTROL)
    return {
      AUDIO::PLUGIN::Event::CONTROLLER, at, edge.number,
      worded(edge.track, edge.lane, edge.number, edge.value)};
  return {AUDIO::PLUGIN::Event::PROGRAM, at, edge.number, 0};
}

static_assert(SOUND::TRANSPORT::SHORTEST >= SOUND::RENDER::BLOCK);

namespace {
using namespace SOUND;

auto beats(Whole frame) -> Float {
  return Float(SCORE::pulsed(frame, TRANSPORT::held().tempos)) / Float(PULSES);
}

}  // namespace

auto SOUND::RENDER::walk(Whole start, Whole frames) -> Walk {
  return walk(start, frames, true);
}

auto SOUND::RENDER::walk(Whole start, Whole frames, Flag cycling) -> Walk {
  const Flag cycled = cycling && TRANSPORT::held().looping;
  Walk shaped = walk(start, frames, cycled ? TRANSPORT::cycled(start) : Span{});
  if (start == NONE) return shaped;
  const Vector<Tempo> &tempos = TRANSPORT::held().tempos;
  shaped.tempo = TRANSPORT::paced(SCORE::pulsed(start, tempos));
  shaped.beats = ::beats(start);
  shaped.turned = ::beats(shaped.from);
  return shaped;
}
