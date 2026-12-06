// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdlib>
#include <format>

#include "../kind.hpp"
#include "../commands.hpp"

namespace {
using namespace SOUND;

auto counted(const String &token) -> Whole {
  return std::strtoul(token.c_str(), nullptr, 10);
}

}  // namespace

void SOUND::COMMANDS::lane(SHELL::Session &session) {
  if (session.arguments.size() < 3)
    return session.print(
      "lane <track> <audio|notes|control|program|logic|data>");
  const Whole track = ::counted(session.arguments[1]);
  const Whole kind = KIND::meant(session.arguments[2]);
  const STRING::Hot rest = KIND::GET::rest(kind);
  if (rest[0] != '\0')
    return session.print(std::format("lane refused: {}", rest));
  const Whole lane = laned(track, kind);
  if (lane == NONE) return session.print("lane refused: no such track, kind");
  session.print(
    std::format("lane {} {} on track {}", lane, KIND::spoken(kind), track));
}

void SOUND::COMMANDS::unlane(SHELL::Session &session) {
  if (session.arguments.size() < 3)
    return session.print("unlane <track> <lane>");
  const Whole track = ::counted(session.arguments[1]);
  const Whole lane = ::counted(session.arguments[2]);
  if (!unlaned(track, lane))
    return session.print("unlane refused: no such lane");
  session.print(std::format("unlaned {} on track {}", lane, track));
}
