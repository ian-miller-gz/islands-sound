// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../fade.hpp"
#include "timeline.excerpts.hpp"

namespace {
using namespace SOUND;
using ARRANGEMENT::TRACK::LANE::Clip;

constexpr Whole HALVED = 2;
constexpr Whole LEAST = 1;

auto past(Whole end, Whole offset) -> Whole {
  return end > offset ? end - offset : 0;
}

auto turned(Whole end, Whole width) -> Whole { return ::past(end, width); }

auto copied(const Take &take, Whole from, Whole frames)
  -> Vector<Vector<Float>> {
  Vector<Vector<Float>> lanes;
  for (const Vector<Float> &channel : take.lanes)
    lanes.push_back({channel.begin() + from, channel.begin() + from + frames});
  return lanes;
}

}  // namespace

auto SOUND::TIMELINE::width(Whole frames) -> Whole {
  return std::max(std::min<Whole>(FADE::FLOOR, frames / ::HALVED), ::LEAST);
}

auto SOUND::TIMELINE::level(
  const Clip &span, const Piece &piece, const Guarded &ends, Whole length)
  -> Level {
  const Whole edge = width(span.frames), seam = width(piece.carried);
  Level level = {::past(span.in.frames, piece.offset), length};
  if (ends.head) level.from = std::max(level.from, ::past(edge, piece.offset));
  if (piece.offset > piece.reads)
    level.from = std::max(level.from, ::past(seam, piece.reads));
  const Whole closes = span.frames - piece.offset;
  const Whole out = std::min(span.out.frames, span.frames);
  if (out != 0) level.until = std::min(level.until, ::past(closes, out));
  if (ends.tail) level.until = std::min(level.until, ::turned(closes, edge));
  const Whole turns = piece.carried - piece.reads;
  if (turns < closes)
    level.until = std::min(level.until, ::turned(turns, seam));
  return level.from < level.until ? level : Level{length, length};
}

auto SOUND::TIMELINE::excerpts(
  const Take &take, const Clip &span, const Piece &piece, const Guarded &ends,
  Whole length) -> Vector<Excerpt> {
  const Level plain = level(span, piece, ends, length);
  Vector<Excerpt> excerpts;
  const auto shaded = [&](Whole from, Whole until) {
    if (from >= until) return;
    Vector<Vector<Float>> lanes =
      ::copied(take, piece.reads + from, until - from);
    fade(lanes, span, piece.offset + from);
    guard(
      lanes, span, {piece.offset + from, piece.reads + from, piece.carried},
      ends);
    excerpts.push_back(
      {.lanes = std::move(lanes), .at = from, .frames = until - from});
  };
  shaded(0, plain.from);
  if (plain.from < plain.until)
    excerpts.push_back(
      {take.lanes, plain.from, piece.reads + plain.from,
       plain.until - plain.from});
  shaded(plain.until, length);
  return excerpts;
}
