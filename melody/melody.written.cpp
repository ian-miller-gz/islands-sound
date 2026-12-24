// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <limits>

#include "../score.hpp"
#include "melody.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::MELODY;

constexpr Float LOUDEST = 0.9f, SOFTEST = 0.25f;
constexpr Float DECIBELS = 40.0f;
constexpr Float DECADE = 10.0f;
constexpr Integer AWAY = 2;

auto pitched(Float sung, const Key &key, Flag keyed) -> Whole {
  const Integer near = std::lround(sung);
  Integer best = near;
  Float least = std::numeric_limits<Float>::max();
  for (Integer at = near - AWAY; keyed && at <= near + AWAY; ++at) {
    const Float off = std::abs(sung - Float(at));
    if (off >= least || SCORE::degree(key, Whole(at)) == NONE) continue;
    least = off;
    best = at;
  }
  return Whole(best);
}

auto forced(Float level, Float loud) -> Float {
  return std::max(
    LOUDEST * std::pow(DECADE, (level - loud) / DECIBELS), SOFTEST);
}

auto laid(const Line &line, const Place &place, const Fit &fit)
  -> Vector<Note> {
  Float loud = std::numeric_limits<Float>::lowest();
  for (const Sung &note : line.notes) loud = std::max(loud, note.level);
  Vector<Note> notes;
  for (const Sung &note : line.notes) {
    const Whole from = SCORE::pulsed(place.at + note.at, place.tempos);
    const Whole to =
      SCORE::pulsed(place.at + note.at + note.frames, place.tempos);
    notes.push_back(
      {.pitch = ::pitched(
         note.pitch - line.tuning, SCORE::keyed(place.keys, from), fit.keyed),
       .at = from,
       .length = to - from,
       .velocity = ::forced(note.level, loud)});
  }
  return notes;
}

}  // namespace

auto SOUND::MELODY::written(
  const Line &line, const Place &place, const Fit &fit) -> Score {
  const Whole opens = SCORE::pulsed(place.at, place.tempos);
  const Whole closes = SCORE::pulsed(place.at + place.frames, place.tempos);
  Vector<Note> notes = ::laid(line, place, fit);
  if (fit.grid != 0) notes = gridded(notes, opens, fit.grid);
  Score score;
  for (Whole at = 0; at < notes.size(); ++at) {
    Note note = notes[at];
    Whole ends = std::min(note.at + note.length, closes);
    if (at + 1 < notes.size()) ends = std::min(ends, notes[at + 1].at);
    if (note.at < opens || ends <= note.at) continue;
    note.length = ends - note.at;
    note.at -= opens;
    SCORE::write(score, note);
  }
  return score;
}
