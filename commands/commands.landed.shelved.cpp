// SPDX-License-Identifier: AGPL-3.0-or-later
#include <ranges>

#include "../timeline.hpp"
#include "commands.landed.hpp"

namespace {
using namespace SOUND;
using ARRANGEMENT::TRACK::LANE::Clip;

auto same(const Clip &one, const Clip &two) -> Flag {
  return one.stock == two.stock && one.at == two.at && one.from == two.from &&
         one.frames == two.frames;
}

auto gained(const Placement &one) -> Flag { return one.was.frames != 0; }

}  // namespace

auto SOUND::COMMANDS::LANDED::outtakes(Whole track, Whole lane)
  -> Vector<Clip> {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (track >= tracks.size() || lane >= tracks[track].lanes.size()) return {};
  return tracks[track].lanes[lane].outtakes;
}

auto SOUND::COMMANDS::LANDED::shelved(
  Whole track, Whole lane, const Vector<Clip> &stood) -> Vector<Placement> {
  const Vector<Clip> stands = outtakes(track, lane);
  Vector<Placement> rows;
  Whole met = 0;
  for (Whole at = 0; at < stood.size(); ++at)
    if (met < stands.size() && ::same(stood[at], stands[met]))
      ++met;
    else
      rows.push_back({track, lane, at, stood[at], {}});
  for (; met < stands.size(); ++met)
    rows.push_back({track, lane, met, stands[met], stands[met]});
  return rows;
}

void SOUND::COMMANDS::LANDED::reshelved(
  const Vector<Placement> &rows, Flag back) {
  for (const Placement &one : rows | std::views::reverse)
    if (::gained(one) == back)
      TIMELINE::unspare(one.track, one.lane, one.span, one.placement);
  for (const Placement &one : rows)
    if (::gained(one) != back)
      TIMELINE::spare(one.track, one.lane, one.span, one.placement);
}
