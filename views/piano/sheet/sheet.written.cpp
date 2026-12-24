// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.voices.hpp"

namespace {
using namespace SOUND;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
using SHEET::Chord;
using SHEET::Part;
using SHEET::Piece;

auto opened(const SHEET::Stream &stream, const Piece &piece) -> Chord {
  Chord chord;
  chord.piece = piece;
  chord.staff = stream.staff;
  chord.voice = stream.voice;
  chord.paired = stream.paired;
  return chord;
}

void rested(
  SHEET::Measure &measure, const SHEET::Stream &stream,
  const Vector<Piece> &pieces) {
  if (stream.drums && stream.voice != 0) return;
  for (const Piece &piece : pieces) {
    measure.chords.push_back(::opened(stream, piece));
    measure.chords.back().rest = true;
  }
}

auto sounded(const Part &part, const SHEET::Bar &bar) -> Whole {
  Whole sum = 0, count = 0;
  for (const SHEET::Tone *tone : part.tones)
    if (tone->from >= bar.at) sum += tone->sound.at, ++count;
  return count == 0 ? NONE : sum / count;
}

auto headed(const SHEET::Tone &tone, Flag held, Flag tied) -> SHEET::Head {
  return {
    tone.sound.row,
    tone.sound.pitch,
    tone.sound.loud,
    NONE,
    tone.seat,
    0,
    false,
    held,
    tied,
    tone.sound.row == NONE};
}

void sounding(
  SHEET::Measure &measure, const SHEET::Bar &bar, const SHEET::Stream &stream,
  const Part &part, const Vector<Piece> &pieces) {
  const Whole close = bar.at + bar.length;
  for (Whole at = 0; at < pieces.size(); ++at) {
    Chord chord = ::opened(stream, pieces[at]);
    const Flag last = at + 1 == pieces.size();
    for (const SHEET::Tone *tone : part.tones) {
      const Flag over = part.to == bar.length && tone->to > close;
      chord.heads.push_back(
        ::headed(
          *tone, at > 0 || tone->from < bar.at,
          !stream.drums && (!last || over)));
    }
    std::ranges::sort(chord.heads, {}, &SHEET::Head::seat);
    if (at == 0) chord.raw = ::sounded(part, bar);
    measure.chords.push_back(chord);
  }
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::written(
  Measure &measure, const Bar &bar, const Vector<Part> &parts,
  const Vector<Triplet> &triplets, const Stream &stream) {
  Whole cursor = 0;
  for (const Part &part : parts) {
    if (part.voice != stream.voice) continue;
    if (part.from > cursor)
      ::rested(measure, stream, pieces(bar, cursor, part.from, true, triplets));
    ::sounding(
      measure, bar, stream, part,
      pieces(bar, part.from, part.to, false, triplets));
    cursor = part.to;
  }
  if (cursor < bar.length)
    ::rested(measure, stream, pieces(bar, cursor, bar.length, true, triplets));
}
