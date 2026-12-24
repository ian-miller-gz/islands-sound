// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../timeline.hpp"
#include "../views.warp.hpp"
#include "bands.internal.hpp"
#include "choice.internal.hpp"
#include "grips.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::ARRANGEMENT::Box;
using VIEWS::ARRANGEMENT::Carry;

auto clamped(
  const Vector<Box> &laid, const Vector<Whole> &group,
  Integer travel) -> Integer {
  for (const Whole row : group)
    travel = std::max(travel, -Integer(laid[row].at));
  return travel;
}

auto kinded(const VIEWS::ARRANGEMENT::Row &seat, Whole kind) -> Flag {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  return seat.track < tracks.size() &&
         seat.lane < tracks[seat.track].lanes.size() &&
         tracks[seat.track].lanes[seat.lane].kind == kind;
}

auto shifts(const Vector<Box> &laid, const Vector<Whole> &group, Integer bands)
  -> Flag {
  return std::ranges::all_of(group, [&](Whole row) {
    const Integer band = Integer(laid[row].band) + bands;
    return band >= 0 &&
           ::kinded(VIEWS::ARRANGEMENT::seated(Whole(band)), laid[row].kind);
  });
}

auto followed(const Box &mate, Integer bands, Integer travel) -> Box {
  Box cut = mate;
  cut.at = Whole(Integer(cut.at) + travel);
  if (mate.kind == KIND::NOTES)
    cut.frames = VIEWS::WARP::carried(mate.at, mate.frames, cut.at);
  if (bands == 0) return cut;
  const VIEWS::ARRANGEMENT::Row seat =
    VIEWS::ARRANGEMENT::seated(Whole(Integer(mate.band) + bands));
  cut.track = seat.track;
  cut.lane = seat.lane;
  cut.band = seat.band;
  return cut;
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::clip(const Box &cut, const Box &was)
  -> SOUND::ARRANGEMENT::TRACK::LANE::Clip {
  const Vector<SOUND::ARRANGEMENT::TRACK::LANE::Clip> &spans =
    TIMELINE::spans(was.track, was.lane);
  SOUND::ARRANGEMENT::TRACK::LANE::Clip span = {.stock = cut.stock};
  if (was.placement < spans.size()) span = spans[was.placement];
  span.at = cut.at;
  span.from = cut.from;
  span.frames = cut.frames;
  return span;
}

auto SOUND::VIEWS::ARRANGEMENT::travelled(
  const Claim &claim, const GUI::SAC::STROKE::Gesture &gesture,
  Flag settle) -> Vector<Carry> {
  const Vector<Box> &laid = boxes();
  const Box lead = landing(claim, gesture, settle);
  const Vector<Whole> group = mates(claim.row);
  const Integer travel =
    ::clamped(laid, group, Integer(lead.at) - Integer(laid[claim.row].at));
  const Integer aimed = Integer(lead.band) - Integer(laid[claim.row].band);
  const Integer bands = ::shifts(laid, group, aimed) ? aimed : 0;
  Vector<Carry> moved;
  for (const Whole row : group)
    moved.push_back({row, ::followed(laid[row], bands, travel)});
  std::sort(
    moved.begin(), moved.end(), [travel](const Carry &one, const Carry &two) {
      return travel > 0 ? one.cut.at > two.cut.at : one.cut.at < two.cut.at;
    });
  return moved;
}
