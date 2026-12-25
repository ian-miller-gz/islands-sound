// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <chrono>
#include <utility>

#include "../graph.hpp"
#include "../master.hpp"
#include "render.click.hpp"
#include "render.hpp"
#include "render.live.hpp"
#include "render.probe.hpp"
#include "render.voice.hpp"
#include "render.voice.internal.hpp"
#include "../transport.hpp"

namespace SOUND::RENDER::VOICE {
namespace {

using Instant = std::chrono::steady_clock;

auto now() -> Whole {
  return std::chrono::duration_cast<std::chrono::nanoseconds>(
           Instant::now().time_since_epoch())
    .count();
}

auto quantized(Float held) -> AUDIO::Sample {
  return static_cast<AUDIO::Sample>(MASTER::softened(held) * (SCALE - 1.0f));
}

auto beats(const TRANSPORT::Statement &want, Whole frame) -> Float {
  const Float ahead = Float(frame) - Float(want.anchor);
  return want.beats + ahead * want.tempo / (60.0f * Float(RATE));
}

auto walked(AUDIO::Sample *into, Whole made, Whole run) -> Flag {
  TRANSPORT::advance(run);
  const TRANSPORT::Statement &want = TRANSPORT::block();
  const Span cycle = want.looping ? Span{want.from, want.to} : Span{};
  RENDER::Walk walk =
    RENDER::walk(want.playing ? TRANSPORT::started() : NONE, run, cycle);
  walk.tempo = want.tempo;
  walk.beats = beats(want, TRANSPORT::started());
  walk.turned = beats(want, walk.from);
  if (!RENDER::block(walk, run)) return false;
  const Vector<Vector<AUDIO::PLUGIN::Sample>> &lanes = RENDER::sounded(clock);
  if (lanes.size() < CHANNELS) return false;
  const Float *tick = CLICK::ticked(want, run);
  for (Whole frame = 0; frame < run; ++frame) {
    const Float click = tick == nullptr ? 0.0f : tick[frame];
    for (Whole at = 0; at < width; ++at) into[(made + frame) * width + at] = 0;
    for (Whole channel = 0; channel < CHANNELS; ++channel)
      into[(made + frame) * width + std::min(lane + channel, width - 1)] =
        quantized(lanes[channel][frame] + click);
  }
  return true;
}

auto counted(AUDIO::Sample *into, Whole made, Whole run) -> Flag {
  begun.fetch_add(1);
  GRAPH::SIGNAL::clean();
  const Whole head = GRAPH::SIGNAL::counted();
  const Flag walk = walked(into, made, run);
  if (GRAPH::SIGNAL::touched() && GRAPH::SIGNAL::counted() != head)
    torn.fetch_add(1);
  ended.fetch_add(1);
  return walk;
}

}  // namespace

auto pulled(AUDIO::Sample *into, Whole frames, void *) -> Whole {
  call.previous = std::exchange(call.head, now());
  Whole made = 0;
  paced(frames);
  while (made < frames) {
    const Whole hold = TRANSPORT::pending();
    const Whole run = std::min<Whole>(
      {frames - made, RENDER::BLOCK, hold == 0 ? RENDER::BLOCK : hold});
    call.made = made;
    GRAPH::PLAN::adopt();
    LIVE::drain(run);
    const Flag walk = counted(into, made, run);
    LIVE::spend();
    if (!walk) break;
    PROBE::clicked(into, made, run);
    ONSET::heard(into, made, run);
    made += run;
  }
  if (made < frames) underruns.fetch_add(1);
  call.ended = now();
  LOAD::count(call.ended - call.head, frames);
  return made;
}

}  // namespace SOUND::RENDER::VOICE
