// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../stock.hpp"
#include "timeline.doors.hpp"

namespace SOUND::TIMELINE {

void fade(
  Vector<Vector<Float>> &lanes, const ARRANGEMENT::TRACK::LANE::Clip &span,
  Whole offset);

struct Guarded {
  Flag head = false, tail = false;
};

struct Piece {
  Whole offset = 0, reads = 0, carried = 0;
};

auto guarded(const Vector<ARRANGEMENT::TRACK::LANE::Clip> &clips, Whole clip)
  -> Guarded;

auto width(Whole frames) -> Whole;

void guard(
  Vector<Vector<Float>> &lanes, const ARRANGEMENT::TRACK::LANE::Clip &span,
  const Piece &piece, const Guarded &ends);

struct Level {
  Whole from = 0, until = 0;
};

auto level(
  const ARRANGEMENT::TRACK::LANE::Clip &span, const Piece &piece,
  const Guarded &ends, Whole length) -> Level;

auto excerpts(
  const Take &take, const ARRANGEMENT::TRACK::LANE::Clip &span,
  const Piece &piece, const Guarded &ends, Whole length) -> Vector<Excerpt>;

}  // namespace SOUND::TIMELINE
