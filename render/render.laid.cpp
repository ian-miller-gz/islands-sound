// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "render.internal.hpp"

namespace {
using namespace SOUND;

constexpr Whole SPAN = 512;

using Scratch = AUDIO::PLUGIN::Sample[SPAN];

void added(
  Scratch &heard, const Excerpt &excerpt, Whole channel, Whole from,
  Whole frames, Whole offset) {
  if (channel >= excerpt.lanes.size()) return;
  const Whole opens = std::max(from, excerpt.at);
  const Whole closes = std::min(from + frames, excerpt.at + excerpt.frames);
  const Vector<Float> &lane = excerpt.lanes[channel];
  if (RENDER::LATE::rising(excerpt.entry)) {
    for (Whole at = opens; at < closes; ++at)
      heard[at - from] += lane[excerpt.from + at - excerpt.at] *
                          RENDER::LATE::gain(excerpt.entry, offset + at - from);
    return;
  }
  for (Whole at = opens; at < closes; ++at)
    heard[at - from] += lane[excerpt.from + at - excerpt.at];
}

}  // namespace

void SOUND::RENDER::laid(
  const Vector<Excerpt> &excerpts, Whole channel, const Pass &pass,
  const Leg &leg, Flag round, Vector<AUDIO::PLUGIN::Sample> &into) {
  for (Whole done = 0; done < leg.frames; done += ::SPAN) {
    const Whole frames = std::min(::SPAN, leg.frames - done);
    Scratch heard = {};
    for (const Excerpt &excerpt : excerpts)
      ::added(
        heard, excerpt, channel, leg.start + done, frames, leg.offset + done);
    for (Whole at = 0; at < frames; ++at)
      into[leg.offset + done + at] +=
        heard[at] * WRAP::gain(pass, leg.start, done + at, round);
  }
}
