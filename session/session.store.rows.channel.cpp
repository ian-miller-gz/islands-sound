// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../kind.hpp"
#include "session.store.span.hpp"

namespace {

constexpr Whole ABSENT = 0;
constexpr Whole FIRST = 1;

}  // namespace

auto SOUND::SESSION::channelled(
  const ARRANGEMENT::TRACK::Lane &lane, const String &lead) -> String {
  if (
    !KIND::channelled(lane.kind) ||
    lane.channel == ARRANGEMENT::TRACK::LANE::UNSTATED)
    return {};
  const Whole counted =
    lane.channel == NONE ? ::ABSENT : lane.channel + ::FIRST;
  return std::format("{}{} {}\n", lead, CHANNELLED, counted);
}

void SOUND::SESSION::channel(
  std::istringstream &line, ARRANGEMENT::TRACK::Lane &lane) {
  Whole counted = ::ABSENT;
  line >> counted;
  const Flag held = counted != ::ABSENT && counted <= KIND::CHANNELS;
  lane.channel = held ? counted - ::FIRST : NONE;
}
