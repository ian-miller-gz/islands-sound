// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <sstream>

#include "../timeline.hpp"
#include "commands.hush.hpp"
#include "commands.internal.hpp"

namespace {
using namespace SOUND;

struct Seat {
  Whole track = NONE, lane = NONE;
};

auto seat(const String &said, char parting) -> Seat {
  std::istringstream line(said);
  Seat seat;
  line >> seat.track;
  if (line.peek() == parting) line.ignore() >> seat.lane;
  return seat;
}

auto solos() -> String {
  String said;
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  for (Whole track = 0; track < tracks.size(); ++track) {
    if (tracks[track].solo) said += std::format("{} ", track);
    for (Whole lane = 0; lane < tracks[track].lanes.size(); ++lane)
      if (tracks[track].lanes[lane].solo)
        said += std::format("{}.{} ", track, lane);
  }
  if (!said.empty()) said.pop_back();
  return said;
}

void released() {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  for (Whole track = 0; track < tracks.size(); ++track) {
    TIMELINE::solo(track, NONE, false);
    for (Whole lane = 0; lane < tracks[track].lanes.size(); ++lane)
      TIMELINE::solo(track, lane, false);
  }
}

}  // namespace

auto SOUND::COMMANDS::CHANGE::muted(const Change &change) -> String {
  const Seat seat = ::seat(change.at, ' ');
  return TIMELINE::muted(seat.track, seat.lane) ? HISTORY::WORD::ON
                                                : HISTORY::WORD::OFF;
}

auto SOUND::COMMANDS::CHANGE::muted(const Change &change, const String &value)
  -> Flag {
  const Seat seat = ::seat(change.at, ' ');
  return TIMELINE::mute(seat.track, seat.lane, value == HISTORY::WORD::ON);
}

auto SOUND::COMMANDS::CHANGE::soloed(const Change &) -> String {
  return ::solos();
}

auto SOUND::COMMANDS::CHANGE::soloed(const Change &, const String &value)
  -> Flag {
  ::released();
  std::istringstream line(value);
  for (String token; line >> token;) {
    const Seat seat = ::seat(token, '.');
    TIMELINE::solo(seat.track, seat.lane, true);
  }
  return true;
}

auto SOUND::COMMANDS::muted(Whole track, Whole lane, Flag on) -> Flag {
  const String at = lane == NONE ? std::format("{}", track)
                                 : std::format("{} {}", track, lane);
  if (track >= TIMELINE::held().tracks.size()) return false;
  if (TIMELINE::muted(track, lane) == on) return false;
  return kept(
    {.word = HISTORY::WORD::MUTE,
     .at = at,
     .now = on ? HISTORY::WORD::ON : HISTORY::WORD::OFF},
    std::format("{} {}", on ? "mute" : "unmute", at));
}

auto SOUND::COMMANDS::soloed(Whole track, Whole lane, Flag adding) -> Flag {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (track >= tracks.size()) return false;
  if (lane != NONE && lane >= tracks[track].lanes.size()) return false;
  const String seat = lane == NONE ? std::format("{}", track)
                                   : std::format("{}.{}", track, lane);
  const String stood = ::solos();
  const Flag lit = TIMELINE::soloed(track, lane);
  TIMELINE::solo(track, lane, !lit);
  String now = lit || adding ? ::solos() : seat;
  CHANGE::soloed({}, stood);
  return kept(
    {.word = HISTORY::WORD::SOLO, .now = now},
    std::format("{} {}", lit ? "unsolo" : "solo", seat));
}
