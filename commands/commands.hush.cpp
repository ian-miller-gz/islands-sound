// SPDX-License-Identifier: AGPL-3.0-or-later
#include <charconv>
#include <format>

#include "../timeline.hpp"
#include "commands.hush.hpp"
#include "commands.internal.hpp"

namespace {
using namespace SOUND;

struct Sought {
  Whole track = NONE, lane = NONE;
  String said;
};

auto counted(const String &token) -> Whole {
  Whole value = NONE;
  const char *end = token.data() + token.size();
  const std::from_chars_result read = std::from_chars(token.data(), end, value);
  return read.ec == std::errc() && read.ptr == end ? value : NONE;
}

auto sought(const SHELL::Session &session) -> Sought {
  Sought asked;
  const Vector<String> &given = session.arguments;
  if (given.size() > 1) asked.track = ::counted(given[1]);
  Whole next = 2;
  if (given.size() > next && ::counted(given[next]) != NONE)
    asked.lane = ::counted(given[next++]);
  if (given.size() > next) asked.said = given[next];
  return asked;
}

auto seated(const Sought &asked) -> Flag {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (asked.track >= tracks.size()) return false;
  return asked.lane == NONE || asked.lane < tracks[asked.track].lanes.size();
}

auto stated(STRING::Hot name, const Sought &asked) -> String {
  const String lane =
    asked.lane == NONE ? String() : std::format(" lane {}", asked.lane);
  const String worn = COMMANDS::hushed(asked.track, asked.lane);
  return std::format(
    "{} track {}{}{}", name, asked.track, lane,
    worn.empty() ? String(" off") : worn);
}

}  // namespace

auto SOUND::COMMANDS::hushed(Whole track, Whole lane) -> String {
  return String(TIMELINE::muted(track, lane) ? " muted" : "") +
         (TIMELINE::soloed(track, lane) ? " solo" : "");
}

void SOUND::COMMANDS::mute(SHELL::Session &session) {
  const Sought asked = ::sought(session);
  if (!::seated(asked))
    return session.print("mute <track> [<lane>] [on|off]: no such seat");
  if (asked.said == HISTORY::WORD::ON || asked.said == HISTORY::WORD::OFF)
    muted(asked.track, asked.lane, asked.said == HISTORY::WORD::ON);
  session.print(::stated("mute", asked));
}

void SOUND::COMMANDS::solo(SHELL::Session &session) {
  const Sought asked = ::sought(session);
  if (!::seated(asked))
    return session.print("solo <track> [<lane>] [flip|add]: no such seat");
  if (asked.said == "flip" || asked.said == "add")
    soloed(asked.track, asked.lane, asked.said == "add");
  session.print(::stated("solo", asked));
}
