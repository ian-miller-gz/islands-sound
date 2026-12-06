// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../../timeline.hpp"
#include "lane.mark.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot COUNTED = "{}#{}";
constexpr char MARK = '#';

auto named(const ARRANGEMENT::Track &track, const String &name) -> Flag {
  return std::ranges::any_of(
    track.lanes,
    [&](const ARRANGEMENT::TRACK::Lane &lane) { return lane.name == name; });
}

}  // namespace

auto SOUND::VIEWS::LANE::keyed(
  const SOUND::ARRANGEMENT::Track &track, Whole lane)
  -> String {
  if (lane >= track.lanes.size()) return {};
  const String &name = track.lanes[lane].name;
  Whole earlier = 0;
  for (Whole row = 0; row < lane; ++row)
    if (track.lanes[row].name == name) ++earlier;
  if (earlier == 0) return name;
  String key = std::format(::COUNTED, name, earlier + 1);
  while (::named(track, key)) key += ::MARK;
  return key;
}
