// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../../kind.hpp"
#include "../../timeline.hpp"
#include "../views.split.regions.hpp"
#include "lane.internal.hpp"

namespace {
using namespace SOUND;
namespace LANE = SOUND::VIEWS::LANE;

constexpr Whole RECORDS[] = {KIND::AUDIO, KIND::NOTES, KIND::CONTROL};
constexpr STRING::Hot LINE = "mark track {} lane {} kind {}";
constexpr STRING::Hot LIT = "lit track {} lane {}";

auto attended() -> Whole {
  const Whole track = VIEWS::ATTENTION::attended();
  return track < TIMELINE::held().tracks.size() ? track : NONE;
}

auto kind(Whole track, Whole lane) -> Whole {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (track >= tracks.size() || lane >= tracks[track].lanes.size()) return NONE;
  return tracks[track].lanes[lane].kind;
}

auto first(Whole track, Whole kind) -> LANE::Mark {
  if (track == NONE || kind == NONE) return {};
  const Whole count = TIMELINE::held().tracks[track].lanes.size();
  for (Whole lane = 0; lane < count; ++lane)
    if (::kind(track, lane) == kind) return {track, lane, kind};
  return {};
}

}  // namespace

auto SOUND::VIEWS::LANE::records(Whole kind) -> Flag {
  return std::ranges::contains(::RECORDS, kind);
}

auto SOUND::VIEWS::LANE::stored() -> Mark & { return ATTENTION::viewed().mark; }

void SOUND::VIEWS::LANE::mark(Whole track, Whole lane) {
  const Whole kind = ::kind(track, lane);
  if (kind == NONE) return;
  stored() = {track, lane, kind};
  ATTENTION::viewed().beside.clear();
  faced(stored());
}

auto SOUND::VIEWS::LANE::marked() -> Mark {
  const Mark &held = stored();
  const Whole track = ::attended();
  if (track == NONE || held.kind == NONE) return {};
  if (track != held.track) return ::first(track, held.kind);
  return ::kind(held.track, held.lane) == held.kind ? held : Mark{};
}

void SOUND::VIEWS::LANE::join(Whole track, Whole lane) {
  const Mark one = {track, lane, ::kind(track, lane)};
  const Mark first = marked();
  if (one.kind == NONE || one == first) return;
  if (first.lane == NONE) return mark(track, lane);
  Vector<Mark> &beside = ATTENTION::viewed().beside;
  if (std::erase(beside, one) == 0) beside.push_back(one);
}

auto SOUND::VIEWS::LANE::selected() -> Vector<Mark> {
  const Mark first = marked();
  if (first.lane == NONE) return {};
  Vector<Mark> lanes = {first};
  if (first != stored()) return lanes;
  for (const Mark &one : ATTENTION::viewed().beside)
    if (::kind(one.track, one.lane) == one.kind) lanes.push_back(one);
  return lanes;
}

void SOUND::VIEWS::LANE::marked(SHELL::Session &session) {
  const Vector<Mark> lanes = selected();
  if (lanes.empty()) return;
  const Mark mark = lanes.front();
  for (const Mark &one : lanes)
    session.print(
      std::format(::LINE, one.track, one.lane, KIND::spoken(one.kind)));
  if (lit()) session.print(std::format(::LIT, mark.track, mark.lane));
}

auto SOUND::VIEWS::LANE::lit() -> Flag {
  return (VIEWS::beneath() ? SPLIT::BELOW : SPLIT::UPPER) == SPLIT::focused();
}

auto SOUND::VIEWS::LANE::edited(Whole kind) -> Mark {
  const Mark mark = marked();
  if (mark.kind == kind) return mark;
  return ::first(::attended(), kind);
}
