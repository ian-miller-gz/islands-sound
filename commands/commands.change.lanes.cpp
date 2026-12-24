// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <sstream>

#include "../commands.hpp"
#include "../graph.hpp"
#include "../kind.hpp"
#include "../timeline.hpp"
#include "commands.change.hpp"
#include "commands.channel.hpp"

namespace {
using namespace SOUND;
using Lane = ARRANGEMENT::TRACK::Lane;

struct Where {
  Whole track = NONE, lane = NONE;
  String root;
};

auto where(const Change &change) -> Where {
  Where found;
  std::istringstream counted(change.at);
  counted >> found.track >> found.lane;
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (found.track >= tracks.size()) return {};
  if (GRAPH::rooted(tracks[found.track].root))
    found.root = tracks[found.track].root;
  return found;
}

auto laned(const Where &found) -> const Lane * {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (found.track >= tracks.size()) return nullptr;
  const Vector<Lane> &lanes = tracks[found.track].lanes;
  return found.lane < lanes.size() ? &lanes[found.lane] : nullptr;
}

auto said(Flag on) -> String {
  return on ? HISTORY::WORD::ON : HISTORY::WORD::OFF;
}

auto out(const Change &change) -> Whole {
  const Whole cut = change.at.rfind(' ');
  return cut == String::npos ? NONE
                             : COMMANDS::counted(change.at.substr(cut + 1));
}

auto node(const Change &change) -> String {
  return change.at.substr(0, change.at.rfind(' '));
}

}  // namespace

auto SOUND::COMMANDS::CHANGE::admitted(const Change &change) -> String {
  const ::Where found = ::where(change);
  if (found.root.empty()) return {};
  return ::said(GRAPH::admitted(found.root, found.lane) != NONE);
}

auto SOUND::COMMANDS::CHANGE::admitted(
  const Change &change, const String &value) -> Flag {
  const ::Where found = ::where(change);
  return !found.root.empty() &&
         GRAPH::admit(found.root, found.lane, value == HISTORY::WORD::ON);
}

auto SOUND::COMMANDS::CHANGE::bypassed(const Change &change) -> String {
  return ::said(GRAPH::bypassed(::node(change), ::out(change)));
}

auto SOUND::COMMANDS::CHANGE::bypassed(
  const Change &change, const String &value) -> Flag {
  const STRING::Hot refused =
    GRAPH::bypass(::node(change), ::out(change), value == HISTORY::WORD::ON);
  return refused[0] == '\0';
}

auto SOUND::COMMANDS::CHANGE::kinded(const Change &change) -> String {
  const ::Lane *lane = ::laned(::where(change));
  if (lane == nullptr) return {};
  return std::format("{} {}", KIND::spoken(lane->kind), lane->map);
}

auto SOUND::COMMANDS::CHANGE::kinded(const Change &change, const String &value)
  -> Flag {
  const ::Where found = ::where(change);
  std::istringstream spoken(value);
  String kind, map;
  spoken >> kind >> std::ws;
  std::getline(spoken, map);
  if (!TIMELINE::kind(found.track, found.lane, KIND::meant(kind))) return false;
  if (
    !found.root.empty() &&
    GRAPH::recast(found.root, found.lane, KIND::meant(kind)))
    mirror(found.track, found.root);
  if (!map.empty()) TIMELINE::map(found.track, found.lane, map);
  return true;
}
