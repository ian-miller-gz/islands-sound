// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../history.hpp"
#include "../transport.hpp"
#include "views.internal.hpp"

namespace {
using namespace SOUND;

auto apart(Whole one, Whole two) -> Whole {
  return one > two ? one - two : two - one;
}

void dropped(Whole from, Whole to) {
  if (!COMMANDS::looped(VIEWS::pulsed(from), VIEWS::pulsed(to), String()))
    return;
  TRANSPORT::loop(true);
}

auto nearest(Whole head, Whole tail) -> Whole {
  const Vector<Span> &loops = TRANSPORT::held().loops;
  Whole near = NONE, best = 0;
  for (Whole at = 0; at < loops.size(); ++at) {
    const Whole from = VIEWS::framed(loops[at].from);
    const Whole to = VIEWS::framed(loops[at].to);
    const Whole gap = head >= to ? head - to : (tail <= from ? from - tail : 0);
    if (near == NONE || gap < best) near = at, best = gap;
  }
  return near;
}

auto reach(const Span &loop, Whole head, Whole tail) -> Span {
  if (head >= loop.to) return {loop.from, tail};
  if (tail <= loop.from) return {head, loop.to};
  if (::apart(head, loop.from) <= ::apart(tail, loop.to))
    return {head, loop.to};
  return {loop.from, tail};
}

void stretched(Whole near, Whole head, Whole tail) {
  const Span held = TRANSPORT::held().loops[near];
  const Span to = ::reach(
    {VIEWS::framed(held.from), VIEWS::framed(held.to)}, head, tail);
  const Span pulses{VIEWS::pulsed(to.from), VIEWS::pulsed(to.to)};
  if (pulses.from == held.from && pulses.to == held.to) return;
  HISTORY::begin();
  COMMANDS::looped(held.from);
  if (!COMMANDS::looped(pulses.from, pulses.to, held.text))
    COMMANDS::looped(held.from, held.to, held.text);
  HISTORY::end();
}

}  // namespace

auto SOUND::VIEWS::framed(Whole pulses) -> Whole {
  return SCORE::framed(pulses, TRANSPORT::held().tempos);
}

auto SOUND::VIEWS::pulsed(Whole frames) -> Whole {
  return SCORE::pulsed(frames, TRANSPORT::held().tempos);
}

void SOUND::VIEWS::cycled(Integer at, Whole span) {
  const Integer end = at + Integer(span);
  if (end <= 0) return;
  const Whole head = at < 0 ? 0 : Whole(at);
  const Whole tail = Whole(end);
  const Whole near = ::nearest(head, tail);
  if (near == NONE) return ::dropped(head, tail);
  ::stretched(near, head, tail);
}

void SOUND::VIEWS::cycled() {
  const Setting &setting = TRANSPORT::held();
  if (!setting.loops.empty()) return TRANSPORT::loop(!setting.looping);
  const Span bar =
    TRANSPORT::barred(TRANSPORT::pulsed(TRANSPORT::marker().position));
  if (bar.to <= bar.from) return;
  if (COMMANDS::looped(bar.from, bar.to, String())) TRANSPORT::loop(true);
}
