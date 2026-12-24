// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <format>

#include "../inventory.hpp"
#include "../melody.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "commands.counted.hpp"
#include "commands.offer.hpp"

namespace {
using namespace SOUND;
using ARRANGEMENT::TRACK::LANE::Clip;

constexpr STRING::Hot NAME = "melody";
constexpr STRING::Hot HELP = "lists sung notes";
constexpr STRING::Hot USAGE = "melody <track> <lane> <placement> [grid] [key]";
constexpr STRING::Hot REFUSED = "melody refused: no audio clip";
constexpr STRING::Hot COUNT = "melody {} tuning {}";
constexpr STRING::Hot LINE = "sung {} at {} for {} velocity {:.2f}";
constexpr STRING::Hot KEYED = "key";
constexpr Whole LEAST = 4;
constexpr Float CENTS = 100.0f;

auto stands(Whole track, Whole lane, Whole placement) -> Flag {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  return track < tracks.size() && lane < tracks[track].lanes.size() &&
         tracks[track].lanes[lane].kind == KIND::AUDIO &&
         placement < tracks[track].lanes[lane].clips.size();
}

auto gridded(const Vector<String> &parts) -> Flag {
  return parts.size() > ::LEAST && parts[::LEAST] != ::KEYED;
}

auto fitted(const Vector<String> &parts) -> MELODY::Fit {
  return {
    .grid = ::gridded(parts) ? COMMANDS::counted(parts[::LEAST]) : 0,
    .keyed = parts.back() == ::KEYED};
}

void melody(SHELL::Session &session) {
  const Vector<String> &parts = session.arguments;
  if (parts.size() < ::LEAST) return session.print(::USAGE);
  if (!COMMANDS::numbered(session, 1, ::gridded(parts) ? ::LEAST : ::LEAST - 1))
    return;
  const Whole track = COMMANDS::counted(parts[1]),
              lane = COMMANDS::counted(parts[2]);
  const Whole placement = COMMANDS::counted(parts[3]);
  if (!::stands(track, lane, placement)) return session.print(::REFUSED);
  const Clip &clip =
    TIMELINE::held().tracks[track].lanes[lane].clips[placement];
  const MELODY::Line line =
    MELODY::read(TIMELINE::sounded(INVENTORY::held(), clip));
  const Setting &song = TRANSPORT::held();
  const Score score = MELODY::written(
    line, {clip.at, clip.frames, song.tempos, song.keys}, ::fitted(parts));
  session.print(
    std::format(
      ::COUNT, score.notes.size(), std::lround(line.tuning * ::CENTS)));
  for (const Note &note : score.notes)
    session.print(
      std::format(::LINE, note.pitch, note.at, note.length, note.velocity));
}

[[maybe_unused]] const Flag offered =
  COMMANDS::offer({{::NAME, ::HELP, ::melody}});

}  // namespace
