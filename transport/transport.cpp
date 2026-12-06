// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "transport.internal.hpp"

namespace {

SOUND::TRANSPORT::Clockwork works;

}  // namespace

auto SOUND::TRANSPORT::clockwork() -> Clockwork & { return works; }

namespace {
using namespace SOUND;

auto paced(Whole frame) -> Tempo {
  const Vector<Tempo> &tempos = works.setting.tempos;
  const Whole pulse = SCORE::pulsed(frame, tempos);
  Tempo row = tempos.empty() ? Tempo{} : tempos.front();
  for (const Tempo &one : tempos)
    if (one.at <= pulse) row = one;
  return row;
}

}  // namespace

void SOUND::TRANSPORT::state() {
  const Span cycle = cycled();
  const Tempo row = ::paced(marker().position);
  works.want.from = cycle.from;
  works.want.to = cycle.to;
  works.want.looping = works.setting.looping;
  works.want.tempo = row.tempo;
  works.want.anchor = SCORE::framed(row.at, works.setting.tempos);
  works.want.beats = Float(row.at) / Float(PULSES);
  works.want.click = clicked(
    SCORE::pulsed(marker().position, works.setting.tempos), works.want.click);
  works.deck.publish(works.want);
}

void SOUND::TRANSPORT::play() {
  works.want.playing = true;
  state();
}

void SOUND::TRANSPORT::stop() {
  works.want.playing = false;
  state();
}

void SOUND::TRANSPORT::locate(Whole frame) {
  works.want.mark = frame;
  ++works.want.locates;
  state();
}

auto SOUND::TRANSPORT::cycled() -> Span { return cycled(marker().position); }

auto SOUND::TRANSPORT::cycled(Whole at) -> Span {
  for (const Span &loop : works.setting.loops) {
    const Span span{
      SCORE::framed(loop.from, works.setting.tempos),
      SCORE::framed(loop.to, works.setting.tempos)};
    if (span.to >= span.from + SHORTEST && at >= span.from && at < span.to)
      return span;
  }
  return {};
}

void SOUND::TRANSPORT::tend() {
  const Span cycle = cycled();
  const Tempo row = ::paced(marker().position);
  const Flag paced = row.tempo != works.want.tempo ||
                     Float(row.at) / Float(PULSES) != works.want.beats;
  const Click click = clicked(
    SCORE::pulsed(marker().position, works.setting.tempos), works.want.click);
  const Flag metred = click.origin != works.want.click.origin ||
                      click.pulse != works.want.click.pulse ||
                      click.bar != works.want.click.bar;
  if (
    cycle.from != works.want.from || cycle.to != works.want.to || paced ||
    metred)
    state();
}

auto SOUND::TRANSPORT::held() -> const Setting & { return works.setting; }

auto SOUND::TRANSPORT::mark() -> Whole { return works.want.mark; }

auto SOUND::TRANSPORT::seconds(Whole frames) -> Float {
  return static_cast<Float>(frames) / static_cast<Float>(RATE);
}

void SOUND::TRANSPORT::adopt(const Setting &setting) {
  works.setting = setting;
  for (Tempo &row : works.setting.tempos)
    row.tempo = std::clamp(row.tempo, SLOWEST, FASTEST);
  works.setting.looping = setting.looping && !setting.loops.empty();
  works.want.playing = false;
  works.want.mark = 0;
  ++works.want.locates;
  state();
}
