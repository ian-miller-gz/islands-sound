// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <filesystem>

#include "../timeline.hpp"
#include "diagnosis.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot LOST = "why.clip.lost";
constexpr STRING::Hot SILENT = "why.clip.silent";

auto opening(const Vector<Vector<Float>> &lanes) -> Whole {
  Whole first = NONE;
  for (const Vector<Float> &lane : lanes) {
    const auto at = std::ranges::find_if(lane, [](Float sample) {
      return std::abs(sample) > DIAGNOSIS::FAINTEST;
    });
    if (at != lane.end()) first = std::min<Whole>(first, at - lane.begin());
  }
  return first;
}

}  // namespace

auto SOUND::DIAGNOSIS::clipped(
  const Voice &voice, STRING::Hot key,
  const ARRANGEMENT::TRACK::LANE::Clip &clip) -> Cause {
  return {
    .key = key,
    .said = {TIMELINE::called(INVENTORY::held(), clip)},
    .place = CLIP,
    .at = {voice.track, voice.lane, voice.placement, {}}};
}

auto SOUND::DIAGNOSIS::recorded(
  Voice &voice, const ARRANGEMENT::TRACK::LANE::Clip &clip, const Take &take)
  -> Cause {
  if (!take.unread && take.lanes.empty() && !take.path.empty()) {
    Cause lost = clipped(voice, ::LOST, clip);
    lost.said.push_back(std::filesystem::path(take.path).filename().string());
    return lost;
  }
  if (TIMELINE::derived(clip.stock, clip).pending) return owe(voice), Cause{};
  const Whole first = ::opening(TIMELINE::sounded(INVENTORY::held(), clip));
  if (first == NONE) return clipped(voice, ::SILENT, clip);
  voice.span = {.from = clip.at + first, .to = clip.at + clip.frames};
  return {};
}
