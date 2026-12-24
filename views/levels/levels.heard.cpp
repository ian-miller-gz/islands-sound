// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <common/clock.hpp>

#include "../../graph.hpp"
#include "../../stage.hpp"
#include "../../timeline.hpp"
#include "levels.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::LEVELS::Heard;
using VIEWS::LEVELS::Meter;

constexpr Float FULL = 1.0f;
constexpr Float FALL = 30.0f;
constexpr Float STAND = 1.5f;
constexpr Float LONGEST = 0.25f;
constexpr Meter SILENCE = {
  {STAGE::SILENT, STAGE::SILENT}, {STAGE::SILENT, STAGE::SILENT}};

Map<String, Meter> meters;
Float last = 0.0f;

auto loud(Float peak) -> Float {
  if (peak <= 0.0f) return STAGE::SILENT;
  return std::max(STAGE::loud(peak), STAGE::SILENT);
}

void fetched(Heard &heard, Float peak, Float passed) {
  const Float level = ::loud(peak), fall = ::FALL * passed;
  heard.level = std::max({level, heard.level - fall, STAGE::SILENT});
  heard.since += passed;
  if (heard.level >= heard.hold) {
    heard.hold = heard.level;
    heard.since = 0.0f;
  } else if (heard.since > ::STAND) {
    heard.hold = std::max(heard.hold - fall, heard.level);
  }
  heard.clipped = heard.clipped || peak > ::FULL;
}

auto passed() -> Float {
  const Float now = CLOCK::GET::elapsed();
  const Float span = std::clamp(now - ::last, 0.0f, ::LONGEST);
  ::last = now;
  return span;
}

}  // namespace

void SOUND::VIEWS::LEVELS::hear() {
  const Float span = ::passed();
  Map<String, Meter> read;
  for (const ARRANGEMENT::Track &track : TIMELINE::held().tracks) {
    void *stage =
      GRAPH::rooted(track.root) ? GRAPH::instance(track.root) : nullptr;
    if (stage == nullptr) continue;
    const STAGE::Peak peak = STAGE::metered(stage);
    Meter one = meter(track.root);
    ::fetched(one.left, peak.left, span);
    ::fetched(one.right, peak.right, span);
    read.emplace(track.root, one);
  }
  ::meters.swap(read);
}

auto SOUND::VIEWS::LEVELS::meter(const String &root) -> const Meter & {
  const auto found = ::meters.find(root);
  return found == ::meters.end() ? ::SILENCE : found->second;
}

void SOUND::VIEWS::LEVELS::cleared(const String &root) {
  const auto found = ::meters.find(root);
  if (found == ::meters.end()) return;
  found->second.left.clipped = false;
  found->second.right.clipped = false;
}

auto SOUND::VIEWS::LEVELS::share(Float level) -> Float {
  const Float at = (level - STAGE::SILENT) / (STAGE::LOUDEST - STAGE::SILENT);
  return std::clamp(at, 0.0f, 1.0f);
}
