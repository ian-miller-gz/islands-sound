// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/stroke.hpp>

#include "../../history.hpp"
#include "../../text.hpp"
#include "../../timeline.hpp"
#include "../views.ask.hpp"
#include "bands.internal.hpp"
#include "grips.internal.hpp"
#include "ruler.internal.hpp"
#include "stroke.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot KIND = "told.drop.kind";
using VIEWS::ARRANGEMENT::Box;
using VIEWS::ARRANGEMENT::Carry;

auto moved(const Box &cut, const Box &was) -> Placement {
  return {
    .track = cut.track,
    .lane = cut.lane,
    .placement = cut.placement,
    .span = VIEWS::ARRANGEMENT::clip(cut, was),
    .was = VIEWS::ARRANGEMENT::clip(was, was)};
}

auto still(const Box &cut, const Box &was) -> Flag {
  return cut.track == was.track && cut.lane == was.lane && cut.at == was.at &&
         cut.from == was.from && cut.frames == was.frames;
}

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::spanned(const Vector<Carry> &carried) {
  Vector<Placement> shaped;
  for (const Carry &carry : carried) {
    const Box was = VIEWS::ARRANGEMENT::boxes()[carry.row];
    if (::still(carry.cut, was)) continue;
    if (TIMELINE::span(
          carry.cut.track, carry.cut.lane, carry.cut.placement,
          VIEWS::ARRANGEMENT::clip(carry.cut, was)))
      shaped.push_back(::moved(carry.cut, was));
  }
  if (!shaped.empty())
    HISTORY::record(
      {.act = VIEWS::ARRANGEMENT::MOVED,
       .verb = Edit::CHANGED,
       .placements = shaped});
}

namespace {

void shaped(const Box &cut, const Box &was) {
  if (::still(cut, was)) return;
  if (!TIMELINE::span(
        cut.track, cut.lane, cut.placement, VIEWS::ARRANGEMENT::clip(cut, was)))
    return;
  HISTORY::record(
    {.act = VIEWS::ARRANGEMENT::SHAPED,
     .verb = Edit::CHANGED,
     .placements = {::moved(cut, was)}});
}

auto strange(const Box &box, Float down) -> Flag {
  const VIEWS::ARRANGEMENT::Row seat = VIEWS::ARRANGEMENT::row(down);
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (seat.track >= tracks.size()) return false;
  if (seat.lane >= tracks[seat.track].lanes.size()) return false;
  return tracks[seat.track].lanes[seat.lane].kind != box.kind;
}

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::grips() {
  const GUI::SAC::STROKE::Gesture gesture = VIEWS::ARRANGEMENT::stroke();
  if (!gesture.closed || !gesture.dragged) return;
  const Claim claim = claimed(gesture);
  if (claim.row == NONE) return;
  HISTORY::begin();
  if (claim.end != NONE) {
    ::shaped(landing(claim, gesture, snapping()), boxes()[claim.row]);
    return HISTORY::end();
  }
  if (::strange(boxes()[claim.row], gesture.to.at.y))
    VIEWS::TOLD::say(TEXT::get(::KIND));
  const Vector<Carry> carried = travelled(claim, gesture, snapping());
  if (carried.empty()) return HISTORY::end();
  const Flag stayed = std::ranges::all_of(carried, [](const Carry &carry) {
    const Box &was = boxes()[carry.row];
    return carry.cut.track == was.track && carry.cut.lane == was.lane;
  });
  if (stayed && !crowded(carried))
    spanned(carried);
  else
    relaid(carried);
  HISTORY::end();
}
