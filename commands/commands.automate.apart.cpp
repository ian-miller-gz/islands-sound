// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../history.hpp"
#include "../inventory.hpp"
#include "../timeline.hpp"
#include "commands.automate.hpp"

namespace {
using namespace SOUND;
using ARRANGEMENT::TRACK::Lane;
using ARRANGEMENT::TRACK::LANE::Clip;

struct Copy {
  Whole stood = NONE, stands = NONE;
};

auto among(const Lane &lane, Whole stock) -> Flag {
  const auto placed = [stock](const Clip &clip) { return clip.stock == stock; };
  return std::ranges::any_of(lane.clips, placed) ||
         std::ranges::any_of(lane.outtakes, placed);
}

auto shared(const Lane &lane, Whole stock) -> Flag {
  for (const ARRANGEMENT::Track &track : TIMELINE::held().tracks)
    for (const Lane &other : track.lanes)
      if (&other != &lane && ::among(other, stock)) return true;
  return false;
}

auto copied(Whole stock) -> Whole {
  const Stock held = INVENTORY::held().stocks[stock];
  const Whole fresh = INVENTORY::add(held.name, held.kind);
  if (fresh == NONE) return stock;
  INVENTORY::length(fresh, held.length);
  INVENTORY::content(fresh, held);
  return fresh;
}

auto stands(const Lane &lane, Whole stock, Vector<Copy> &copies) -> Whole {
  for (const Copy &one : copies)
    if (one.stood == stock) return one.stands;
  const Flag held = stock < INVENTORY::held().stocks.size();
  copies.push_back(
    {stock, held && ::shared(lane, stock) ? ::copied(stock) : stock});
  return copies.back().stands;
}

auto pointed(const Placement &one, Flag shelved) -> Flag {
  return one.was.stock != one.span.stock &&
         TIMELINE::restate(
           one.track, one.lane, one.placement, one.was, one.span, shelved);
}

}  // namespace

void SOUND::COMMANDS::AUTOMATE::apart(Whole track, Whole lane) {
  const Lane &row = TIMELINE::held().tracks[track].lanes[lane];
  Vector<Copy> copies;
  Edit edit = {.act = ACT, .verb = Edit::CHANGED};
  for (const Flag shelved : {false, true}) {
    const Vector<Clip> clips = shelved ? row.outtakes : row.clips;
    for (Whole at = 0; at < clips.size(); ++at) {
      Placement one = {track, lane, at, clips[at], clips[at]};
      one.span.stock = ::stands(row, one.was.stock, copies);
      if (::pointed(one, shelved))
        (shelved ? edit.shelved : edit.relaid).push_back(one);
    }
  }
  if (!edit.relaid.empty() || !edit.shelved.empty()) HISTORY::record(edit);
}
