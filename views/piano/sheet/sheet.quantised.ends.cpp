// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.quantised.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;

constexpr Whole EXACT = 1, STEP = PULSES / 4, FINE = PULSES / 8;
constexpr Whole HALVES = 2, THREE = 3, FOUR = 4;
constexpr Whole LINES[] = {PULSES, PULSES / HALVES};

using Bars = Vector<SHEET::Bar>;

auto rounded(Whole at, Whole step) -> Whole {
  return (at + step / ::HALVES) / step * step;
}

auto gap(Whole one, Whole two) -> Whole {
  return one > two ? one - two : two - one;
}

auto third(const Vector<SHEET::Triplet> &triplets, Whole staff, Whole at)
  -> const SHEET::Triplet * {
  for (const SHEET::Triplet &one : triplets)
    if (one.staff == staff && at > one.at && at <= one.close) return &one;
  return nullptr;
}

auto played(const SHEET::Tone &tone, const Bars &bars, Whole end, Whole next)
  -> Whole {
  if (next != NONE && ::gap(end, next) <= ::STEP) return next;
  const Whole held = end > tone.from ? end - tone.from : 0;
  const Whole share = held < PULSES ? ::HALVES : ::FOUR;
  for (const Whole line : ::LINES) {
    const Whole close = std::min(SHEET::ahead(bars, end, line), next);
    if (close > end && (close - end) * share <= held) return close;
  }
  return SHEET::lined(bars, end, ::STEP);
}

auto drawn(const SHEET::Tone &tone, const Bars &bars, Whole end) -> Flag {
  return ::gap(tone.sound.at, tone.from) <= ::EXACT &&
         ::gap(end, SHEET::lined(bars, end, ::STEP)) <= ::EXACT;
}

auto ended(
  const SHEET::Tone &tone, const Bars &bars, Whole next,
  const Vector<SHEET::Triplet> &triplets) -> Whole {
  const Whole end = tone.sound.at + tone.sound.length;
  const SHEET::Triplet *three = ::third(triplets, tone.staff, end);
  if (three != nullptr) {
    const Whole step = (three->close - three->at) / ::THREE;
    return three->at + ::rounded(end - three->at, step);
  }
  if (::drawn(tone, bars, end)) return SHEET::lined(bars, end, ::STEP);
  return ::played(tone, bars, end, next);
}

auto least(
  const SHEET::Tone &tone, const Bars &bars,
  const Vector<SHEET::Triplet> &triplets) -> Whole {
  const SHEET::Triplet *three = ::third(triplets, tone.staff, tone.from + 1);
  if (three != nullptr) return (three->close - three->at) / ::THREE;
  const Whole into = tone.from - bars[SHEET::held(bars, tone.from)].at;
  return into % ::STEP == 0 ? ::STEP : ::FINE;
}

auto parted(const SHEET::Tone &tone, Whole next) -> Flag {
  const Whole end = tone.sound.at + tone.sound.length;
  return next != NONE && end <= next + ::FINE / ::HALVES;
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::ended(
  std::span<Tone> tones, const Vector<Bar> &bars,
  const Vector<Triplet> &triplets) {
  Whole next = NONE;
  for (Whole at = tones.size(); at-- > 0;) {
    if (at + 1 < tones.size() && tones[at + 1].from > tones[at].from)
      next = tones[at + 1].from;
    const Whole floor = tones[at].from + ::least(tones[at], bars, triplets);
    const Whole end = ::ended(tones[at], bars, next, triplets);
    tones[at].to = std::max(floor, end);
    if (::parted(tones[at], next)) tones[at].to = std::min(tones[at].to, next);
  }
}
