// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <iterator>
#include <sstream>

#include "../graph.hpp"
#include "../kind.hpp"
#include "../timeline.hpp"
#include "commands.force.hpp"
#include "commands.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot MODES[] = {"written", "scaled", "fixed"};

struct Where {
  Whole track = NONE, lane = NONE;
};

auto where(const Change &change) -> Where {
  Where found;
  std::istringstream counted(change.at);
  counted >> found.track >> found.lane;
  return found;
}

auto laned(const Where &found) -> const ARRANGEMENT::TRACK::Lane * {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (found.track >= tracks.size()) return nullptr;
  const Vector<ARRANGEMENT::TRACK::Lane> &lanes = tracks[found.track].lanes;
  if (found.lane >= lanes.size()) return nullptr;
  return lanes[found.lane].kind == KIND::NOTES ? &lanes[found.lane] : nullptr;
}

auto spoken(const Force &force) -> String {
  if (force.mode == Force::WRITTEN) return ::MODES[Force::WRITTEN];
  return std::format("{} {}", ::MODES[force.mode], force.amount);
}

auto fetched(const String &value) -> Force {
  std::istringstream said(value);
  String mode;
  Force force;
  said >> mode;
  for (force.mode = 0; force.mode < std::size(::MODES); ++force.mode)
    if (mode == ::MODES[force.mode]) break;
  if (force.mode != Force::WRITTEN && !(said >> force.amount))
    force.mode = std::size(::MODES);
  return force;
}

}  // namespace

auto SOUND::COMMANDS::CHANGE::forced(const Change &change) -> String {
  const ARRANGEMENT::TRACK::Lane *lane = ::laned(::where(change));
  return lane == nullptr ? String() : ::spoken(lane->force);
}

auto SOUND::COMMANDS::CHANGE::forced(const Change &change, const String &value)
  -> Flag {
  const ::Where found = ::where(change);
  const Force force = ::fetched(value);
  if (!TIMELINE::force(found.track, found.lane, force)) return false;
  GRAPH::force(TIMELINE::held().tracks[found.track].root, found.lane, force);
  return true;
}

auto SOUND::COMMANDS::forced(Whole track, Whole lane, const Force &force)
  -> Flag {
  const Change change = {
    .word = HISTORY::WORD::FORCE,
    .at = std::format("{} {}", track, lane),
    .now = ::spoken(force)};
  const String stood = stated(change);
  if (stood.empty() || !ranged(force)) return false;
  return stood == change.now || kept(change);
}
