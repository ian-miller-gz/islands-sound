// SPDX-License-Identifier: AGPL-3.0-or-later
#include "commands.exports.form.hpp"

#include <algorithm>

#include "../transport.hpp"
#include "commands.export.hpp"

namespace {
using namespace SOUND;

auto looped() -> Span {
  const Span standing = TRANSPORT::cycled();
  const Setting &setting = TRANSPORT::held();
  if (standing.to > standing.from || setting.loops.empty()) return standing;
  return {
    SCORE::framed(setting.loops.front().from, setting.tempos),
    SCORE::framed(setting.loops.front().to, setting.tempos)};
}

auto covered(const Vector<TIMELINE::Placed> &clips) -> Span {
  Span span = {NONE, 0};
  for (const TIMELINE::Placed &place : clips) {
    const Vector<ARRANGEMENT::TRACK::LANE::Clip> laid =
      TIMELINE::spans(place.track, place.lane);
    if (place.clip >= laid.size()) continue;
    const ARRANGEMENT::TRACK::LANE::Clip &clip = laid[place.clip];
    span.from = std::min(span.from, clip.at);
    span.to = std::max(span.to, clip.at + clip.frames);
  }
  return span.to == 0 ? Span{} : span;
}

}  // namespace

auto SOUND::COMMANDS::EXPORTS::spanned(const Form &form) -> Span {
  if (form.range == LOOP) return ::looped();
  if (form.range == CLIPS) return ::covered(form.clips);
  return COMMANDS::spanned();
}

auto SOUND::COMMANDS::EXPORTS::bounded(const Form &form) -> Flag {
  if (form.tail != AUTOMATIC) return form.tail == CUT;
  if (form.range == SONG) return TAIL::bounded();
  return form.range == LOOP;
}
