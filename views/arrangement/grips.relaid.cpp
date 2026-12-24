// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../../commands.hpp"
#include "../../timeline.hpp"
#include "../lane/lane.mark.hpp"
#include "choice.internal.hpp"
#include "grips.internal.hpp"
#include "tracks.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::ARRANGEMENT::Box;
using VIEWS::ARRANGEMENT::Carry;

auto standing(const Vector<Carry> &moved) -> Vector<Placement> {
  const Vector<Box> &laid = VIEWS::ARRANGEMENT::boxes();
  Vector<Placement> stood;
  for (const Carry &carry : moved) {
    const Box &was = laid[carry.row];
    stood.push_back(
      {was.track, was.lane, was.placement, VIEWS::ARRANGEMENT::clip(was, was)});
  }
  return stood;
}

auto landed(const Vector<Carry> &moved) -> Vector<Placement> {
  const Vector<Box> &laid = VIEWS::ARRANGEMENT::boxes();
  Vector<Placement> landing;
  for (const Carry &carry : moved)
    landing.push_back(
      {carry.cut.track, carry.cut.lane, NONE,
       VIEWS::ARRANGEMENT::clip(carry.cut, laid[carry.row])});
  return landing;
}

auto phrased(const Vector<Carry> &moved) -> String {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  const Whole track = moved.front().cut.track;
  return std::format(
    "{} {} clip{} to {}", VIEWS::ARRANGEMENT::MOVED, moved.size(),
    moved.size() == 1 ? "" : "s",
    track < tracks.size() ? tracks[track].name : String());
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::lodged(
  STRING::Hot act, const String &said, const Vector<Placement> &landing,
  const Vector<Placement> &stood) -> Vector<Placement> {
  const Vector<Placement> placed =
    COMMANDS::SPLIT::lodged(act, said, landing, stood);
  Vector<Whole> rows;
  for (const Placement &one : placed)
    rows.push_back(rowed(one.track, one.lane, one.placement));
  chosen(rows);
  return placed;
}

void SOUND::VIEWS::ARRANGEMENT::relaid(Vector<Carry> moved) {
  std::sort(moved.begin(), moved.end(), [](const Carry &one, const Carry &two) {
    return one.cut.at < two.cut.at;
  });
  const Vector<Placement> placed =
    lodged(MOVED, ::phrased(moved), ::landed(moved), ::standing(moved));
  if (placed.empty()) return;
  GUI::set(document(), TRACKS::ROWS, GUI::Cursor{placed.front().track});
  LANE::mark(placed.front().track, placed.front().lane);
}
