// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdlib>
#include <format>

#include "../timeline.hpp"
#include "../views.hpp"
#include "commands.destinations.hpp"

namespace {
using namespace SOUND;

constexpr Whole TRACK = 1;
constexpr Integer BASE = 10;
constexpr STRING::Hot LINE = "route {} {}";
constexpr STRING::Hot APART = " ";
constexpr STRING::Hot LOST = " lost";

auto line(Whole track, Whole lane) -> String {
  const VIEWS::Route route = VIEWS::routed(track, lane);
  const String reading = VIEWS::said(route);
  String told = std::format(::LINE, track, lane);
  if (!reading.empty()) told += ::APART + reading;
  return route.lost ? told + ::LOST : told;
}

}  // namespace

void SOUND::COMMANDS::routes(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() <= ::TRACK) return session.print("routes <track>");
  const Whole track = std::strtoul(said[::TRACK].c_str(), nullptr, ::BASE);
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (track >= tracks.size())
    return session.print("routes refused: no such track");
  for (Whole lane = 0; lane < tracks[track].lanes.size(); ++lane)
    session.print(::line(track, lane));
}
