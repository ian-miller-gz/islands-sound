// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdlib>
#include <format>

#include "../graph.hpp"
#include "../kind.hpp"
#include "../timeline.hpp"
#include "commands.channel.hpp"

namespace {
using namespace SOUND;

constexpr Whole TRACK = 1, LANE = 2, VALUE = 3;

auto counted(const String &token) -> Whole {
  return std::strtoul(token.c_str(), nullptr, 10);
}

auto laned(Whole track, Whole lane) -> const ARRANGEMENT::TRACK::Lane * {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (track >= tracks.size() || lane >= tracks[track].lanes.size())
    return nullptr;
  return &tracks[track].lanes[lane];
}

auto stated(Whole track, Whole lane) -> String {
  return COMMANDS::CHANGE::channelled(
    {.word = HISTORY::WORD::CHANNEL, .at = std::format("{} {}", track, lane)});
}

}  // namespace

void SOUND::COMMANDS::channel(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() <= ::LANE)
    return session.print("channel <track> <lane> [none|1-16]");
  const Whole track = ::counted(said[::TRACK]);
  const Whole lane = ::counted(said[::LANE]);
  const ARRANGEMENT::TRACK::Lane *held = ::laned(track, lane);
  if (held == nullptr) return session.print("channel refused: no such lane");
  if (said.size() > ::VALUE) {
    if (!KIND::channelled(held->kind))
      return session.print(
        std::format("channel refused: {}", KIND::spoken(held->kind)));
    if (!channel(track, lane, said[::VALUE]))
      return session.print(std::format("channel refused: {}", said[::VALUE]));
  }
  session.print(
    std::format("channel {} {} {}", track, lane, ::stated(track, lane)));
}

void SOUND::COMMANDS::mirror(Whole track, const String &root) {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (track >= tracks.size()) return;
  const Vector<ARRANGEMENT::TRACK::Lane> &lanes = tracks[track].lanes;
  for (Whole lane = 0; lane < lanes.size(); ++lane) {
    GRAPH::channel(root, lane, lanes[lane].channel);
    GRAPH::force(root, lane, lanes[lane].force);
  }
}

void SOUND::COMMANDS::mirror(const String &root) {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  for (Whole track = 0; track < tracks.size(); ++track)
    if (tracks[track].root == root) mirror(track, root);
}
