// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "control.internal.hpp"

namespace {
using namespace SOUND;
using CONTROL::Live;

constexpr Whole PATIENCE = PACE::SECOND;

auto gathered(const Live &live) -> Flag {
  if (!live.brought || live.stream == AUDIO::INPUT::NONE) return true;
  if (CONTROL::instant() > live.ended + ::PATIENCE) return true;
  const Whole reach = CONTROL::moved(live.take.frames, -live.take.shift);
  return JOURNAL::GET::stood() >= JOURNAL::GET::opened() + reach;
}

void trimmed(Live &live) {
  if (!live.brought) return;
  for (Vector<Float> &lane : live.take.sound.heard)
    lane.resize(std::min(
      lane.size(), CONTROL::moved(live.take.frames, -live.take.shift)));
}

}  // namespace

auto SOUND::CONTROL::closed(Live &live) -> Flag {
  if (live.gathering && !::gathered(live)) return false;
  if (std::exchange(live.gathering, false)) JOURNAL::close();
  if (!JOURNAL::closed(live.take.sound)) return false;
  ::trimmed(live);
  live.closing = false;
  return true;
}
