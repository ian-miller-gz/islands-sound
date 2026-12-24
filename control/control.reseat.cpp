// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "control.internal.hpp"

namespace {
using namespace SOUND;
using CONTROL::Arm;

void settled(const Vector<Arm> &arms, Flag dropped) {
  CONTROL::Live &live = CONTROL::standing();
  live.arms = arms;
  live.track = arms.empty() ? NONE : arms.front().track;
  live.lane = arms.empty() ? NONE : arms.front().lane;
  if (dropped) CONTROL::arm(false);
}

}  // namespace

void SOUND::CONTROL::reseat(Whole track, Flag stands) {
  Vector<Arm> arms = standing().arms;
  if (!stands)
    std::erase_if(arms, [&](const Arm &arm) { return arm.track == track; });
  for (Arm &arm : arms) {
    if (stands && arm.track >= track) arm.track += 1;
    if (!stands && arm.track > track) arm.track -= 1;
  }
  if (standing().track != NONE && arms.empty()) lift();
  ::settled(arms, false);
}

void SOUND::CONTROL::reseat(Whole track, Whole lane, Flag stands) {
  Vector<Arm> arms = standing().arms;
  const auto named = [&](const Arm &arm) {
    return arm.track == track && arm.lane != NONE;
  };
  const auto left = [&](const Arm &arm) {
    return !stands && named(arm) && arm.lane == lane;
  };
  const Flag gone = std::ranges::any_of(arms, left);
  if (gone && arms.size() == 1) return ::settled({{.track = track}}, true);
  std::erase_if(arms, left);
  for (Arm &arm : arms) {
    if (stands && named(arm) && arm.lane >= lane) arm.lane += 1;
    if (!stands && named(arm) && arm.lane > lane) arm.lane -= 1;
  }
  ::settled(arms, false);
}

void SOUND::CONTROL::carry(Whole from, Whole to) {
  Vector<Arm> arms = standing().arms;
  for (Arm &arm : arms) {
    if (arm.track == from)
      arm.track = to;
    else if (from < arm.track && arm.track <= to)
      arm.track -= 1;
    else if (to <= arm.track && arm.track < from)
      arm.track += 1;
  }
  ::settled(arms, false);
}
