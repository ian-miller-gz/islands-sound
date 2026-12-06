// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdlib>
#include <format>

#include "../kind.hpp"
#include "../timeline.hpp"
#include "commands.force.hpp"
#include "commands.internal.hpp"

namespace {
using namespace SOUND;

constexpr Whole TRACK = 1, LANE = 2;

auto counted(const String &token) -> Whole {
  return std::strtoul(token.c_str(), nullptr, 10);
}

}  // namespace

void SOUND::COMMANDS::force(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() <= ::LANE) return session.print("force <track> <lane>");
  const Whole track = ::counted(said[::TRACK]);
  const Whole lane = ::counted(said[::LANE]);
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (track >= tracks.size() || lane >= tracks[track].lanes.size())
    return session.print("force refused: no such lane");
  const Whole kind = tracks[track].lanes[lane].kind;
  if (kind != KIND::NOTES)
    return session.print(std::format("force refused: {}", KIND::spoken(kind)));
  session.print(std::format(
    "force {} {} {}", track, lane,
    stated(
      {.word = HISTORY::WORD::FORCE,
       .at = std::format("{} {}", track, lane)})));
}
