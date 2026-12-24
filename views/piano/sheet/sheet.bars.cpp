// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.bars.hpp"
#include "sheet.steps.hpp"

#include "../../../score.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;

constexpr Whole THREE = 3, MOST = 4096;

auto beaten(const TRANSPORT::Section &one) -> Whole {
  const Flag threes = SHEET::compound(one.numerator, one.denominator);
  return threes ? one.beat * ::THREE : one.beat;
}

void keyed(SHEET::Bar &bar, const Vector<Key> &keys) {
  for (const Key &key : keys) {
    if (key.at <= bar.at || key.at >= bar.at + bar.length) continue;
    const Whole at = key.at - bar.at;
    if (!bar.turns.empty() && bar.turns.back().at == at) bar.turns.pop_back();
    if (!SHEET::alike(SHEET::closing(bar), key)) bar.turns.push_back({at, key});
  }
}

void looped(SHEET::Bar &bar, const Vector<Span> &loops) {
  for (const Span &loop : loops) {
    bar.opens = bar.opens || loop.from == bar.at;
    bar.closes = bar.closes || loop.to == bar.at + bar.length;
  }
}

auto stood(const Vector<TRANSPORT::Section> &metres, Whole at) -> Whole {
  Whole held = 0;
  for (Whole one = 1; one < metres.size(); ++one)
    if (metres[one].at <= at) held = one;
  return held;
}

auto opened(const SHEET::Source &source, const SHEET::Bar *last) -> SHEET::Bar {
  const Whole at = last == nullptr ? 0 : last->at + last->length;
  const Whole metre = ::stood(source.metres, at);
  const TRANSPORT::Section &one = source.metres[metre];
  SHEET::Bar bar = {
    at,
    one.bar == 0 ? PULSES * METRE : one.bar,
    last == nullptr ? 1 : last->number + 1,
    one.numerator,
    one.denominator,
    std::max<Whole>(::beaten(one), 1),
    source.drums ? Key{} : SCORE::keyed(source.keys, at)};
  if (metre + 1 < source.metres.size())
    bar.length = std::min(bar.length, source.metres[metre + 1].at - at);
  bar.metred = last == nullptr || last->numerator != bar.numerator ||
               last->denominator != bar.denominator;
  bar.keyed =
    last == nullptr || SHEET::lettered(SHEET::closing(*last), bar.key) != 0.0f;
  if (!source.drums) ::keyed(bar, source.keys);
  bar.spare = at >= source.close;
  ::looped(bar, source.loops);
  return bar;
}

}  // namespace

auto SOUND::VIEWS::ROLL::SHEET::barred(const Source &source) -> Vector<Bar> {
  Vector<Bar> bars;
  Whole spares = 0;
  const Whole least =
    source.close == 0 ? SHEET::SPARES + SHEET::SPARES : SHEET::SPARES;
  while (bars.size() < ::MOST) {
    bars.push_back(::opened(source, bars.empty() ? nullptr : &bars.back()));
    const Bar &last = bars.back();
    if (last.spare) ++spares;
    const Flag filled = spares >= least && spares % SHEET::SPARES == 0;
    if (filled && last.at + last.length > source.reach) break;
  }
  return bars;
}
