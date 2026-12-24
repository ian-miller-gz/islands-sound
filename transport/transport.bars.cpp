// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "transport.internal.hpp"

namespace {
using namespace SOUND;

constexpr Whole WHOLE = 4;
constexpr Whole FIRST = 1;
constexpr Whole MINUTE = 60;

auto standing(Whole pulse) -> TRANSPORT::Section {
  const Vector<TRANSPORT::Section> cuts = TRANSPORT::sections();
  Whole seat = 0;
  while (seat + 1 < cuts.size() && cuts[seat + 1].at <= pulse) ++seat;
  return cuts[seat];
}

auto lined(Whole pulse, Whole step, Whole lean) -> Whole {
  if (step == 0) return pulse;
  const TRANSPORT::Section one = ::standing(pulse);
  const Whole line = one.at + (pulse - one.at + lean) / step * step;
  return one.span == 0 ? line : std::min(line, one.at + one.span);
}

}  // namespace

auto SOUND::TRANSPORT::beaten(const Metre &metre) -> Whole {
  const Whole beat = PULSES * ::WHOLE / std::max(metre.denominator, ::FIRST);
  return std::max(beat, ::FIRST);
}

auto SOUND::TRANSPORT::tempo(Whole pulse) -> Tempo {
  Tempo row;
  for (const Tempo &one : held().tempos)
    if (one.at <= pulse || one.at == 0) row = one;
  return row;
}

auto SOUND::TRANSPORT::framed(Whole pulses) -> Whole {
  return SCORE::framed(pulses, held().tempos);
}

auto SOUND::TRANSPORT::pulsed(Whole frames) -> Whole {
  return SCORE::pulsed(frames, held().tempos);
}

auto SOUND::TRANSPORT::clocked(Whole seconds) -> String {
  return std::format("{}:{:02}", seconds / ::MINUTE, seconds % ::MINUTE);
}

auto SOUND::TRANSPORT::placed(Whole pulse) -> Place {
  const Section one = ::standing(pulse);
  const Whole into = pulse - one.at;
  if (one.bar == 0 || one.beat == 0) return {};
  return {
    one.bars + into / one.bar + ::FIRST, into % one.bar / one.beat + ::FIRST,
    into % one.bar % one.beat};
}

auto SOUND::TRANSPORT::barred(Whole pulse) -> Span {
  const Section one = ::standing(pulse);
  if (one.bar == 0) return {};
  const Whole from = one.at + (pulse - one.at) / one.bar * one.bar;
  const Whole to = from + one.bar;
  return {from, one.span == 0 ? to : std::min(to, one.at + one.span)};
}

auto SOUND::TRANSPORT::snapped(Whole pulse, Whole step) -> Whole {
  return ::lined(pulse, step, step / 2);
}

auto SOUND::TRANSPORT::floored(Whole pulse, Whole step) -> Whole {
  return ::lined(pulse, step, 0);
}

auto SOUND::TRANSPORT::ceiled(Whole pulse, Whole step) -> Whole {
  return ::lined(pulse, step, step == 0 ? 0 : step - 1);
}
