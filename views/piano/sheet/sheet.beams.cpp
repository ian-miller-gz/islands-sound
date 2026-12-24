// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.steps.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
using SHEET::Chord;

constexpr Whole EIGHTH = PULSES / 2, HALVES = 2, FOUR = 4, THREE = 3;

auto flagged(Whole base) -> Whole {
  Whole flags = 0;
  for (Whole value = ::EIGHTH; value >= base && value != 0; value /= ::HALVES)
    ++flags;
  return flags;
}

auto spanned(const SHEET::Bar &bar, Flag eighths) -> Whole {
  if (!eighths || bar.beat != PULSES) return bar.beat;
  if (bar.length == ::FOUR * bar.beat) return bar.length / ::HALVES;
  return bar.length == ::THREE * bar.beat ? bar.length : bar.beat;
}

using Stream = Vector<Chord *>;

auto fine(const Stream &stream, Whole from, Whole to) -> Flag {
  return std::ranges::any_of(stream, [&](const Chord *one) {
    const Flag inside = one->piece.at >= from && one->piece.at < to;
    return inside && (one->flags > 1 || one->piece.three || one->rest);
  });
}

auto grouped(const Stream &stream, const SHEET::Bar &bar, const Chord &chord)
  -> Whole {
  const Whole wide = ::spanned(bar, true);
  const Whole from = chord.piece.at / wide * wide;
  const Whole span =
    ::fine(stream, from, from + wide) ? ::spanned(bar, false) : wide;
  return chord.piece.at / span * span;
}

void joined(const Stream &stream, const SHEET::Bar &bar, Whole &group) {
  Chord *last = nullptr;
  Whole opened = NONE;
  for (Chord *chord : stream) {
    if (chord->rest || chord->flags == 0) {
      last = nullptr;
      continue;
    }
    const Whole span = ::grouped(stream, bar, *chord);
    if (last != nullptr && span == opened) {
      if (last->group == NONE) last->group = group++;
      chord->group = last->group;
    }
    last = chord;
    opened = span;
  }
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::beamed(Measure &measure, const Bar &bar) {
  std::map<std::pair<Whole, Whole>, Stream> streams;
  for (Chord &chord : measure.chords) {
    chord.flags = chord.full ? 0 : ::flagged(chord.piece.base);
    streams[{chord.staff, chord.voice}].push_back(&chord);
  }
  Whole group = 0;
  for (auto &[voice, stream] : streams) ::joined(stream, bar, group);
}
