// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../transport.hpp"
#include "diagnosis.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot LOOPED = "why.loop";

auto ahead(Whole mark) -> Span {
  const Setting &setting = TRANSPORT::held();
  Span first;
  for (const Span &loop : setting.loops) {
    const Span span = {
      .from = SCORE::framed(loop.from, setting.tempos),
      .to = SCORE::framed(loop.to, setting.tempos)};
    if (span.to <= mark || span.to < span.from + TRANSPORT::SHORTEST) continue;
    if (first.to == 0 || span.to < first.to) first = span;
  }
  return first;
}

}  // namespace

auto SOUND::DIAGNOSIS::looped(const Voice &voice) -> Cause {
  const Whole mark = TRANSPORT::mark();
  const Span loop = ::ahead(mark);
  if (!TRANSPORT::held().looping || loop.to <= loop.from) return {};
  const Flag after = voice.span.from >= loop.to;
  const Flag before = voice.span.to <= loop.from && mark >= voice.span.to;
  if (!after && !before) return {};
  return {
    .key = ::LOOPED,
    .said = {named(voice.track)},
    .place = CLIP,
    .at = {voice.track, voice.lane, voice.placement, {}}};
}
