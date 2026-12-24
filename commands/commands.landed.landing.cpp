// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "commands.landed.landing.hpp"

auto SOUND::COMMANDS::LANDED::signalled(const Lanes &lanes) -> Flag {
  return std::ranges::any_of(lanes, [](const Vector<Float> &lane) {
    return std::ranges::any_of(
      lane, [](Float sample) { return sample != 0.0f; });
  });
}

auto SOUND::COMMANDS::LANDED::onto(
  Vector<Landing> &landings, const CONTROL::Arm &on, Whole at) -> Landing & {
  for (Landing &held : landings)
    if (held.on == on && held.at == at) return held;
  landings.push_back({.on = on, .at = at});
  return landings.back();
}

void SOUND::COMMANDS::LANDED::summed(
  Landing &onto, const Lanes &from, Whole before) {
  Lanes &into = onto.lanes;
  if (onto.from < before) {
    for (Vector<Float> &lane : into)
      lane.insert(lane.begin(), before - onto.from, 0.0f);
    onto.from = before;
  }
  const Whole skip = onto.from - before;
  if (into.size() < from.size()) into.resize(from.size());
  for (Whole channel = 0; channel < from.size(); ++channel) {
    if (into[channel].size() < skip + from[channel].size())
      into[channel].resize(skip + from[channel].size(), 0.0f);
    for (Whole frame = 0; frame < from[channel].size(); ++frame)
      into[channel][skip + frame] += from[channel][frame];
  }
}
