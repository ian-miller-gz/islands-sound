// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "control.internal.hpp"

namespace {
using namespace SOUND;

void opened(Whole elapsed, Whole at) {
  CONTROL::note({.kind = CONTROL::Entry::PASSED, .number = at, .at = elapsed});
}

void reached(Whole elapsed) {
  CONTROL::note(
    {.kind = CONTROL::Entry::REACHED,
     .number = CONTROL::standing().tended,
     .at = elapsed,
     .value = Float(CONTROL::standing().lag)});
}

void wrapped(CONTROL::Live &live, const CONTROL::Clock &clock, Whole rounds) {
  const Whole span = clock.to - clock.from;
  const Whole stood = std::clamp(live.position, clock.from, clock.to);
  Whole elapsed = live.take.frames + clock.to - stood;
  for (Whole round = 0; round < rounds; ++round) {
    ::opened(elapsed, clock.from);
    if (round + 1 < rounds) elapsed += span;
  }
  const Whole into = std::clamp(clock.position, clock.from, clock.to);
  ::reached(elapsed + into - clock.from);
}

}  // namespace

void SOUND::CONTROL::clocked(Live &live, const Clock &clock) {
  const Whole rounds = clock.wraps - live.wraps;
  if (rounds != 0 && clock.to > clock.from)
    return ::wrapped(live, clock, rounds);
  if (clock.position >= live.position)
    return ::reached(live.take.frames + clock.position - live.position);
  ::opened(live.take.frames, clock.position);
}

auto SOUND::CONTROL::moved(Whole at, Integer by) -> Whole {
  if (by < 0) return at + Whole(-by);
  return at > Whole(by) ? at - Whole(by) : 0;
}

auto SOUND::CONTROL::passed(const Take &take, Whole elapsed) -> Whole {
  Whole pass = 0;
  while (pass + 1 < take.passes.size() &&
         take.passes[pass + 1].elapsed <= elapsed)
    ++pass;
  return pass;
}

auto SOUND::CONTROL::ended(const Take &take, Whole pass) -> Whole {
  return pass + 1 < take.passes.size() ? take.passes[pass + 1].elapsed
                                       : take.frames;
}

auto SOUND::CONTROL::placed(const Take &take, Whole elapsed) -> Whole {
  if (take.passes.empty()) return take.at + elapsed;
  const Pass &pass = take.passes[passed(take, elapsed)];
  return pass.at + elapsed - pass.elapsed;
}

auto SOUND::CONTROL::spanned(const Take &take) -> Span {
  Span span{take.at, take.at};
  for (Whole pass = 0; pass < take.passes.size(); ++pass) {
    const Pass &one = take.passes[pass];
    const Whole ends = one.at + ended(take, pass) - one.elapsed;
    span.from = std::min(span.from, one.at);
    span.to = std::max(span.to, ends);
  }
  if (take.passes.empty()) span.to = take.at + take.frames;
  return span;
}
