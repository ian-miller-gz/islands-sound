// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../timeline.hpp"
#include "sketch.fades.hpp"
#include "sketch.internal.hpp"

namespace {
using namespace SOUND;
namespace SKETCH = SOUND::VIEWS::ARRANGEMENT::SKETCH;
using VIEWS::ARRANGEMENT::Pip;

auto spanned(const SKETCH::Source &source, Whole reads) -> Whole {
  if (source.window >= source.carried) return source.window;
  return std::min(
    source.window - reads % source.window, source.carried - reads);
}

auto drawn(Float at, Float run, Float loud) -> Pip {
  const Float deep =
    std::max(SKETCH::LINE, SKETCH::ROOM * std::clamp(loud, 0.0f, 1.0f));
  return {
    at, std::min(std::max(SKETCH::TICK, run), 1.0f - at),
    SKETCH::HEAD + (SKETCH::ROOM - deep) * SKETCH::HALF, deep};
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::SKETCH::covered(const Box &box) -> Whole {
  return TIMELINE::RATIO::covered(heard(box));
}

auto SOUND::VIEWS::ARRANGEMENT::SKETCH::waves(const Box &box, const Take &take)
  -> Vector<Pip> {
  const Whole held = covered(box);
  const Whole carried = take.lanes.empty() ? 0 : take.lanes[0].size();
  Vector<Pip> pips;
  if (carried == 0) return pips;
  const Whole window = std::max(carried / WAVES, held / (WAVES * PASSES)) + 1;
  const Source source = {take, PEAKS::GET::level(box.stock), carried, window};
  for (Whole gone = 0; gone < held;) {
    const Whole reads = TIMELINE::wrapped(box.from, gone, carried);
    const Whole run = std::min(::spanned(source, reads), held - gone);
    const Flag end = gone < PEAKS::GRAIN || held - gone - run < PEAKS::GRAIN;
    pips.push_back(
      ::drawn(
        Float(gone) / Float(held), Float(run) / Float(held),
        loud(source, {reads, run, end})));
    gone += run;
  }
  return pips;
}
