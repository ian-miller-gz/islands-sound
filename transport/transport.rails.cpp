// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "transport.internal.hpp"

void SOUND::TRANSPORT::detach() {
  Clockwork &works = clockwork();
  if (works.locates != works.want.locates) return;
  works.want.mark = works.position;
}

namespace {
using namespace SOUND;

auto held(TRANSPORT::Clockwork &works, const TRANSPORT::Statement &want,
          Whole frames) -> Flag {
  if (want.click.counts != works.counts) {
    works.counts = want.click.counts;
    works.left = want.click.count;
  }
  if (!want.playing) works.left = 0;
  const Flag holding = works.left != 0;
  works.ticked = holding ? want.click.count - works.left : NONE;
  works.left -= std::min(works.left, frames);
  return holding;
}

}  // namespace

void SOUND::TRANSPORT::advance(Whole frames) {
  Clockwork &works = clockwork();
  const Statement want = works.deck.read();
  if (want.locates != works.locates) {
    works.locates = want.locates;
    works.position = want.mark;
  }
  const Flag holding = ::held(works, want, frames);
  works.made += frames;
  works.taken = want;
  works.taken.playing = want.playing && !holding;
  works.started = works.position;
  if (works.taken.playing && !works.rolling) works.origin = works.position;
  works.rolling = works.taken.playing;
  if (works.taken.playing) works.position += frames;
  const Whole span = want.to > want.from ? want.to - want.from : 0;
  if (want.looping && span != 0 && works.position >= want.to) {
    works.wraps += 1 + (works.position - want.to) / span;
    works.position = want.from + (works.position - want.to) % span;
  }
  works.mirror.publish(
    {works.position, works.locates, works.wraps,
     holding ? works.counts - 1 : works.counts, works.origin, works.rolling,
     works.made});
}

auto SOUND::TRANSPORT::counting() -> Whole { return clockwork().ticked; }

auto SOUND::TRANSPORT::pending() -> Whole { return clockwork().left; }

auto SOUND::TRANSPORT::block() -> const Statement & {
  return clockwork().taken;
}

auto SOUND::TRANSPORT::started() -> Whole { return clockwork().started; }

auto SOUND::TRANSPORT::made() -> Whole { return clockwork().made; }

auto SOUND::TRANSPORT::marker() -> Marker {
  const Clockwork &works = clockwork();
  const Reading seen = clockwork().mirror.read();
  const Flag reached = seen.locates == works.want.locates;
  const Whole position = reached ? seen.position : works.want.mark;
  return {
    position, works.want.playing, works.want.locates, seen.wraps,
    works.want.playing && seen.counts != works.want.click.counts,
    reached && seen.rolling ? seen.origin : position, seen.made};
}
