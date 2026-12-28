// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <chrono>

#include "transport.internal.hpp"

namespace {
using namespace SOUND;

constexpr Whole FIRST = 1;

using Wall = std::chrono::steady_clock;

Flag door = false;
Whole bars = 0;
Whole awaited = 0;
Wall::time_point begun;

auto elapsed() -> Whole {
  const std::chrono::duration<double> past = Wall::now() - ::begun;
  return Whole(past.count() * double(RATE));
}

void released(TRANSPORT::Clockwork &works) {
  const TRANSPORT::Statement &want = works.want;
  works.counts = want.click.counts;
  works.left = 0;
  works.ticked = NONE;
  works.locates = want.locates;
  works.position = want.mark;
  works.mirror.publish(
    {want.mark, want.locates, works.wraps, works.counts, want.mark, false});
}

}  // namespace

void SOUND::TRANSPORT::CLICK::sound(Flag on) {
  ::door = on;
  state();
}

auto SOUND::TRANSPORT::CLICK::sounding() -> Flag { return ::door; }

void SOUND::TRANSPORT::CLICK::count(Whole bars) { ::bars = bars; }

auto SOUND::TRANSPORT::CLICK::counted() -> Whole { return ::bars; }

auto SOUND::TRANSPORT::clicked(Whole pulse, const Click &stood) -> Click {
  Click click = stood;
  const Metre metre = metred(pulse);
  click.sounding = ::door;
  click.pulse = Float(beaten(metre)) / Float(PULSES);
  click.bar = std::max(metre.numerator, ::FIRST);
  click.origin = Float(metre.at) / Float(PULSES);
  return click;
}

void SOUND::TRANSPORT::play() {
  Clockwork &works = clockwork();
  if (::bars != 0 && !works.want.playing) {
    const Span bar = barred(pulsed(marker().position));
    const Whole frames = framed(bar.to) - framed(bar.from);
    const Whole beats = std::max(metred(bar.from).numerator, ::FIRST);
    works.want.click.count = frames * ::bars;
    works.want.click.stroke = std::max(frames / beats, ::FIRST);
    ++works.want.click.counts;
  }
  works.want.playing = true;
  state();
}

void SOUND::TRANSPORT::CLICK::tend(Flag voiced) {
  Clockwork &works = clockwork();
  const Statement &want = works.want;
  if (voiced || !want.playing || want.click.counts == works.counts) {
    ::awaited = 0;
    return;
  }
  if (::awaited != want.click.counts) {
    ::awaited = want.click.counts;
    ::begun = Wall::now();
  }
  if (::elapsed() >= want.click.count) ::released(works);
}
