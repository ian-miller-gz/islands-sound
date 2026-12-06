// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdlib>
#include <format>

#include "../graph.hpp"
#include "../timeline.hpp"
#include "commands.destinations.hpp"

namespace {
using namespace SOUND;

constexpr Whole TRACK = 1, LANE = 2;
constexpr Integer BASE = 10;
constexpr STRING::Hot WIRED = "wired";
constexpr STRING::Hot HEARD = "heard";

auto counted(const String &token) -> Whole {
  return std::strtoul(token.c_str(), nullptr, ::BASE);
}

auto rooted(Whole track, Whole lane) -> String {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (track >= tracks.size() || lane >= tracks[track].lanes.size()) return {};
  return tracks[track].root;
}

}  // namespace

void SOUND::COMMANDS::destinations(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() <= ::LANE)
    return session.print("destinations <track> <lane>");
  const Whole track = ::counted(said[::TRACK]), lane = ::counted(said[::LANE]);
  const String root = ::rooted(track, lane);
  if (root.empty()) return session.print("destinations refused: no such lane");
  const Vector<GRAPH::Destination> reached = GRAPH::destinations(root, lane);
  if (reached.empty())
    return session.print(std::format("destinations {} {} none", track, lane));
  for (const GRAPH::Destination &each : reached)
    session.print(std::format(
      "destination {} {} {} {}", track, lane, each.node,
      each.wired ? ::WIRED : ::HEARD));
}
