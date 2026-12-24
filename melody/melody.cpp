// SPDX-License-Identifier: AGPL-3.0-or-later
#include "melody.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::MELODY;

constexpr Whole SHORTEST = 6;
constexpr Float UNDER = 30.0f;

struct Read {
  Levels levels;
  Vector<Float> slopes;
};

void sung(const Piece &run, const Read &read, Line &line) {
  Vector<Piece> pieces = stepped(run, line.trace, read.slopes, line.tuning);
  settled(pieces, line.trace, read.slopes);
  pieces.front().struck = true;
  for (const Piece &piece : pieces)
    for (Piece &one : struck(piece, read.levels)) {
      if (one.last - one.first < SHORTEST) continue;
      one.pitch = held(one, line.trace, read.slopes);
      line.notes.push_back(edged(one, read.levels));
    }
}

void hushed(Vector<Sung> &notes) {
  Float loud = -1000.0f;
  for (const Sung &note : notes) loud = std::max(loud, note.level);
  std::erase_if(
    notes, [loud](const Sung &note) { return note.level < loud - UNDER; });
}

}  // namespace

auto SOUND::MELODY::read(const Vector<Vector<Float>> &lanes, Watch watch)
  -> Line {
  Line line;
  const Vector<Float> mono = sifted(lanes);
  if (mono.empty()) return line;
  Read read{.levels = levels(mono), .slopes = {}};
  line.trace = traced(dips(mono, watch), read.levels);
  read.slopes = slopes(line.trace);
  line.tuning = tuned(line.trace, read.slopes);
  for (const Piece &run : runs(line.trace, read.levels))
    ::sung(run, read, line);
  ::hushed(line.notes);
  return line;
}
