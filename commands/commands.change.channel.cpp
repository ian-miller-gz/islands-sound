// SPDX-License-Identifier: AGPL-3.0-or-later
#include <charconv>
#include <format>
#include <sstream>

#include "../graph.hpp"
#include "../timeline.hpp"
#include "commands.channel.hpp"
#include "commands.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot ABSENT = "none";
constexpr Whole FIRST = 1;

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
  return found.lane < lanes.size() ? &lanes[found.lane] : nullptr;
}

auto read(const String &value, Whole &channel) -> Flag {
  if (value == ::ABSENT) {
    channel = NONE;
    return true;
  }
  Whole counted = 0;
  const char *end = value.data() + value.size();
  const auto [stop, fault] = std::from_chars(value.data(), end, counted);
  if (fault != std::errc() || stop != end) return false;
  if (counted < ::FIRST || counted > KIND::CHANNELS) return false;
  channel = counted - ::FIRST;
  return true;
}

}  // namespace

auto SOUND::COMMANDS::CHANGE::channelled(const Change &change) -> String {
  const ARRANGEMENT::TRACK::Lane *lane = ::laned(::where(change));
  if (lane == nullptr) return {};
  if (lane->channel == NONE) return ::ABSENT;
  return std::format("{}", lane->channel + ::FIRST);
}

auto SOUND::COMMANDS::CHANGE::channelled(
  const Change &change, const String &value) -> Flag {
  const ::Where found = ::where(change);
  Whole channel = NONE;
  if (!::read(value, channel)) return false;
  if (!TIMELINE::channel(found.track, found.lane, channel)) return false;
  GRAPH::channel(
    TIMELINE::held().tracks[found.track].root, found.lane, channel);
  return true;
}

auto SOUND::COMMANDS::channel(Whole track, Whole lane, const String &value)
  -> Flag {
  const Change change = {
    .word = HISTORY::WORD::CHANNEL,
    .at = std::format("{} {}", track, lane),
    .now = value};
  const String stood = stated(change);
  if (stood.empty()) return false;
  return stood == value || kept(change);
}
