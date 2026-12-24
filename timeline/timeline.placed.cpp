// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "timeline.derived.hpp"
#include "timeline.internal.hpp"
#include "timeline.ratio.hpp"

namespace {
using namespace SOUND;
using ARRANGEMENT::TRACK::LANE::Clip;

}  // namespace

auto SOUND::TIMELINE::placed(const Clip &clip, const Vector<Whole> &frames)
  -> Vector<Whole> {
  const Derived source = derived(clip.stock, clip);
  if (source.take == nullptr || source.take->lanes.empty()) return {};
  const Whole carried = source.take->lanes[0].size();
  if (carried == 0) return {};
  const Whole from = RATIO::lasting(clip, clip.from);
  Vector<Whole> laid;
  for (Whole frame : frames)
    for (Whole at = opened(frame, from, carried); at < clip.frames;
         at += carried)
      laid.push_back(clip.at + at);
  std::ranges::sort(laid);
  return laid;
}
