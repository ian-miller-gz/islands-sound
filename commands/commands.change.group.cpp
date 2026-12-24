// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../graph.hpp"
#include "commands.group.hpp"
#include "commands.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot ABSENT = "none";
constexpr Whole FIRST = 1;

auto answering(const String &node) -> Flag {
  const Whole stood = GRAPH::at(node);
  return stood != NONE && GRAPH::answers(GRAPH::held().nodes[stood]);
}

auto fetched(const String &value, Whole &channel) -> Flag {
  if (value == ::ABSENT) {
    channel = NONE;
    return true;
  }
  const Whole said = COMMANDS::counted(value);
  if (said < ::FIRST || said > KIND::CHANNELS) return false;
  channel = said - ::FIRST;
  return true;
}

auto spoken(Whole channel) -> String {
  return channel == NONE ? String(::ABSENT)
                         : std::format("{}", channel + ::FIRST);
}

}  // namespace

auto SOUND::COMMANDS::CHANGE::grouped(const Change &change) -> String {
  if (!::answering(change.at)) return {};
  return ::spoken(GRAPH::GET::group(change.at));
}

auto SOUND::COMMANDS::CHANGE::grouped(const Change &change, const String &value)
  -> Flag {
  Whole channel = NONE;
  return ::fetched(value, channel) && GRAPH::group(change.at, channel);
}

auto SOUND::COMMANDS::grouped(const String &node, const String &value) -> Flag {
  const Change change = {
    .word = HISTORY::WORD::GROUP, .at = node, .now = value};
  const String stood = stated(change);
  if (stood.empty()) return false;
  Whole channel = NONE;
  if (!::fetched(value, channel)) return false;
  return stood == value || kept(change);
}

auto SOUND::COMMANDS::grouped(const String &node, Whole channel) -> Flag {
  return grouped(node, ::spoken(channel));
}
