// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "control.internal.hpp"

namespace {
using namespace SOUND;

void grown(Vector<Vector<Float>> &lanes, Whole end) {
  lanes.resize(CHANNELS);
  for (Vector<Float> &lane : lanes)
    if (lane.size() < end) lane.resize(end, 0.0f);
}

auto crossed(const CONTROL::Take &take, Whole lane) -> Flag {
  for (const CONTROL::Crossed &held : take.tapped)
    if (held.lane == lane) return true;
  return false;
}

auto crossing(CONTROL::Take &take, Whole lane, Whole at) -> CONTROL::Crossed & {
  CONTROL::Crossed *last = nullptr;
  for (CONTROL::Crossed &held : take.tapped)
    if (held.lane == lane) last = &held;
  if (last != nullptr && at >= last->reach) return *last;
  take.tapped.push_back(
    {.lane = lane, .at = last == nullptr ? take.at : at});
  return take.tapped.back();
}

}  // namespace

auto SOUND::CONTROL::tap(
  Whole at, Whole lane, const Vector<Vector<Float>> &lanes) -> Whole {
  Live &live = standing();
  if (!live.taking || lanes.empty() || lanes[0].empty()) return 0;
  const Whole frames = lanes[0].size();
  if (at + frames <= live.take.at && !::crossed(live.take, lane)) return 0;
  Crossed &pass = ::crossing(live.take, lane, at);
  if (at + frames <= pass.at) return 0;
  const Whole from = at < pass.at ? pass.at - at : 0;
  const Whole into = at > pass.at ? at - pass.at : 0;
  ::grown(pass.lanes, into + frames - from);
  pass.reach = std::max(pass.reach, at + frames);
  for (Whole channel = 0; channel < CHANNELS && channel < lanes.size();
       ++channel)
    for (Whole frame = from; frame < frames; ++frame)
      pass.lanes[channel][into + frame - from] += lanes[channel][frame];
  return frames - from;
}
