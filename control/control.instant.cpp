// SPDX-License-Identifier: AGPL-3.0-or-later
#include <chrono>

#include "control.internal.hpp"

auto SOUND::CONTROL::instant() -> Whole {
  using namespace std::chrono;
  return Whole(
    duration_cast<nanoseconds>(steady_clock::now().time_since_epoch()).count());
}

auto SOUND::CONTROL::reached(const Live &live, Whole arrived) -> Whole {
  if (!live.voiced || arrived == NONE) return live.take.frames;
  const Whole stands = live.take.frames + SECOND;
  const Whole since =
    arrived > live.tended ? (arrived - live.tended) * RATE / SECOND : 0;
  const Whole before =
    arrived < live.tended ? (live.tended - arrived) * RATE / SECOND : 0;
  const Flag begun = stands + since > before + SECOND;
  return moved(begun ? stands + since - before - SECOND : 0, live.lag);
}
