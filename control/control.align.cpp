// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdlib>

#include "control.internal.hpp"

namespace {
using namespace SOUND;

constexpr Integer FINE = 8;

}  // namespace

void SOUND::CONTROL::offset(Integer frames) { standing().offset = frames; }

auto SOUND::CONTROL::offset() -> Integer { return standing().offset; }

void SOUND::CONTROL::aligned(Live &live) {
  if (!live.voiced || live.stream == AUDIO::INPUT::NONE) return;
  if (live.settled != NONE && live.take.frames >= live.settled) return;
  const Whole arriving = PACE::count(intake(), PACE::framed(live.tended));
  if (arriving == NONE) return;
  if (live.settled == NONE) live.settled = live.take.frames + RATE;
  const Whole behind = JOURNAL::GET::opened() + live.take.frames;
  const Integer shift = Integer(arriving - behind) + live.lag;
  if (std::abs(shift - live.take.shift) < ::FINE) return;
  note({.kind = Entry::SHIFTED, .value = Float(shift)});
}
