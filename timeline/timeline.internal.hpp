// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "timeline.doors.hpp"

namespace SOUND::TIMELINE {

auto standing() -> Arrangement &;

auto stamped(const ARRANGEMENT::Track &track, Whole kind) -> String;

void born(ARRANGEMENT::Track &track);

auto valued(const Curve &curve, Whole at) -> Float;

void fade(
  Laid &stretch, const ARRANGEMENT::TRACK::LANE::Clip &span, Whole offset);

struct Guarded {
  Flag head = false, tail = false;
};

struct Piece {
  Whole offset = 0, reads = 0, carried = 0;
};

auto guarded(const Vector<ARRANGEMENT::TRACK::LANE::Clip> &clips, Whole clip)
  -> Guarded;

void guard(
  Laid &stretch, const ARRANGEMENT::TRACK::LANE::Clip &span, const Piece &piece,
  const Guarded &ends);

auto claimed(const Vector<String> &claims, const String &node) -> Flag;

void parted(Vector<Sounding> &run);

struct Sending {
  Whole track = NONE;
  String root;
  Whole lane = 0;
  Whole from = 0, until = 0;
};

void stamp(
  Vector<Sent> &run, const Sending &where,
  const ARRANGEMENT::TRACK::LANE::Clip &span, Whole carried, const Sent &edge);

void turned(
  Vector<Sent> &run, const Stock &stock, const Sending &where,
  const ARRANGEMENT::TRACK::LANE::Clip &span, Whole grain);

}  // namespace SOUND::TIMELINE
