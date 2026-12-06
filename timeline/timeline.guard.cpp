// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../fade.hpp"
#include "timeline.internal.hpp"

namespace {
using namespace SOUND;
using ARRANGEMENT::TRACK::LANE::Clip;

constexpr Whole HALVED = 2;
constexpr Whole LEAST = 1;
constexpr Whole NEAR = 1;

auto width(Whole frames) -> Whole {
  return std::max(std::min<Whole>(FADE::FLOOR, frames / ::HALVED), ::LEAST);
}

void risen(TIMELINE::Laid &stretch, Whole into, Whole width) {
  if (into >= width) return;
  for (Vector<Float> &lane : stretch.lanes)
    for (Whole at = 0; at < width - into && at < lane.size(); ++at)
      lane[at] *= Float(into + at) / Float(width);
}

void fallen(TIMELINE::Laid &stretch, Whole end, Whole width) {
  for (Vector<Float> &lane : stretch.lanes) {
    const Whole until = std::min<Whole>(end, lane.size());
    for (Whole at = end > width ? end - width : 0; at < until; ++at)
      lane[at] *= Float(end - ::LEAST - at) / Float(width);
  }
}

auto offset(const Clip &span) -> Whole {
  if (span.ratio == Clip{}.ratio) return span.from;
  return Whole(std::lround(std::max(Float(span.from) * span.ratio, 0.0f)));
}

auto continues(const Clip &before, const Clip &after) -> Flag {
  if (before.at + before.frames != after.at) return false;
  if (before.stock != after.stock || before.ratio != after.ratio) return false;
  if (before.cents != after.cents) return false;
  if (before.out.frames != 0 || after.in.frames != 0) return false;
  const Whole closes = ::offset(before) + before.frames;
  const Whole opens = ::offset(after);
  return (closes > opens ? closes - opens : opens - closes) <= ::NEAR;
}

}  // namespace

auto SOUND::TIMELINE::guarded() -> Whole { return FADE::FLOOR; }

auto SOUND::TIMELINE::guarded(const Vector<Clip> &clips, Whole clip)
  -> Guarded {
  Guarded ends = {clips[clip].in.frames == 0, clips[clip].out.frames == 0};
  for (const Clip &other : clips) {
    if (::continues(other, clips[clip])) ends.head = false;
    if (::continues(clips[clip], other)) ends.tail = false;
  }
  return ends;
}

void SOUND::TIMELINE::guard(
  Laid &stretch, const Clip &span, const Piece &piece, const Guarded &ends) {
  const Whole frames = stretch.lanes.empty() ? 0 : stretch.lanes[0].size();
  const Whole edge = ::width(span.frames), seam = ::width(piece.carried);
  if (ends.head) ::risen(stretch, piece.offset, edge);
  if (piece.offset > piece.reads) ::risen(stretch, piece.reads, seam);
  const Whole closes = span.frames - piece.offset;
  if (ends.tail && closes <= frames) ::fallen(stretch, closes, edge);
  const Whole turns = piece.carried - piece.reads;
  if (piece.offset + turns < span.frames && turns <= frames)
    ::fallen(stretch, turns, seam);
}
