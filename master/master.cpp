// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../graph.hpp"
#include "master.internal.hpp"
#include "../render.hpp"

namespace {
using namespace SOUND;

template <typename Each>
auto rendered(Whole from, Whole frames, Flag cycling, Each each) -> Flag {
  if (RENDER::VOICE::lent()) return false;
  const Flag stood = RENDER::VOICE::standing();
  RENDER::VOICE::drop();
  MASTER::readied();
  Flag whole = true;
  Whole at = from;
  for (Whole made = 0; whole && made < frames; made += RENDER::BLOCK) {
    const Whole span = std::min<Whole>(RENDER::BLOCK, frames - made);
    const RENDER::Walk walk = RENDER::walk(at, span, cycling);
    whole = RENDER::block(walk, span);
    if (whole) each(made, span);
    at = RENDER::after(walk, span);
  }
  if (stood) RENDER::VOICE::claim();
  return whole;
}

}  // namespace

auto SOUND::MASTER::bounce(
  const Vector<Source> &sources, Whole from, Whole frames,
  Vector<Vector<Float>> &lanes) -> Flag {
  if (sources.empty()) return false;
  for (const Source &source : sources)
    if (GRAPH::at(source.node) == NONE) return false;
  lanes.clear();
  return ::rendered(from, frames, false, [&](Whole made, Whole span) {
    gathered(lanes, sources, made, span);
  });
}

auto SOUND::MASTER::bounce(Whole frames, Tally &out) -> Flag {
  return bounce(0, frames, out);
}

auto SOUND::MASTER::bounce(Whole from, Whole frames, Tally &out) -> Flag {
  RENDER::TALLY::clear();
  const String clock = GRAPH::clock();
  out = {.frames = frames};
  Folding folding;
  const Flag whole = ::rendered(from, frames, true, [&](Whole, Whole span) {
    out.notes += RENDER::delivered();
    fold(folding, out, RENDER::sounded(clock), span);
  });
  out.digest = folding.digest;
  return whole;
}

void SOUND::MASTER::gathered(
  Vector<Vector<Float>> &lanes, const Vector<Source> &sources, Whole made,
  Whole span) {
  for (const Source &source : sources) {
    const Vector<Vector<AUDIO::PLUGIN::Sample>> &sounded =
      source.out == NONE ? RENDER::sounded(source.node)
                         : RENDER::poured(source.node, source.out);
    if (lanes.size() < sounded.size()) lanes.resize(sounded.size());
    for (Whole lane = 0; lane < sounded.size(); ++lane) {
      if (lanes[lane].size() < made + span)
        lanes[lane].resize(made + span, 0.0f);
      for (Whole frame = 0; frame < span && frame < sounded[lane].size();
           ++frame)
        lanes[lane][made + frame] += sounded[lane][frame];
    }
  }
}

void SOUND::MASTER::readied() {
  GRAPH::flush(true);
  RENDER::plan();
  GRAPH::rest();
  RENDER::restore();
  RENDER::forget();
}
