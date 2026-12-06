// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../control.hpp"
#include "../history.hpp"
#include "../timeline.hpp"
#include "commands.internal.hpp"
#include "commands.landed.hpp"

namespace {
using namespace SOUND;
using ARRANGEMENT::TRACK::Lane;
using ARRANGEMENT::TRACK::LANE::Clip;

auto same(const Clip &one, const Clip &two) -> Flag {
  return one.stock == two.stock && one.at == two.at && one.from == two.from &&
         one.frames == two.frames;
}

auto held(const Vector<Clip> &clips, const Clip &clip) -> Flag {
  for (const Clip &one : clips)
    if (::same(one, clip)) return true;
  return false;
}

void parted(
  Vector<Placement> &into, Whole track, Whole lane, const Vector<Clip> &of,
  const Vector<Clip> &against) {
  for (Whole at = 0; at < of.size(); ++at)
    if (!::held(against, of[at]))
      into.push_back(
        {.track = track, .lane = lane, .placement = at, .span = of[at]});
}

void passed(
  Vector<Placement> &into, Whole track, Whole lane, const Lane &stands,
  const Vector<Lane> &stood) {
  const Lane before = lane < stood.size() ? stood[lane] : Lane();
  for (const Clip &out : stands.outtakes)
    if (!::held(before.outtakes, out) && !::held(before.clips, out))
      into.push_back({.track = track, .lane = lane, .span = out});
}

void recorded(Whole track, const Vector<Lane> &stood) {
  const Vector<Lane> &stands = TIMELINE::held().tracks[track].lanes;
  Edit edit = {.act = String(COMMANDS::LANDED::ACT)};
  for (Whole lane = 0; lane < stands.size(); ++lane) {
    const Vector<Clip> before =
      lane < stood.size() ? stood[lane].clips : Vector<Clip>();
    ::parted(edit.gone, track, lane, before, stands[lane].clips);
    ::parted(edit.placements, track, lane, stands[lane].clips, before);
    ::passed(edit.gone, track, lane, stands[lane], stood);
  }
  if (edit.gone.empty() && edit.placements.empty()) return;
  HISTORY::record(edit);
  HISTORY::act(COMMANDS::LANDED::ACT);
}

}  // namespace

auto SOUND::COMMANDS::landing(Whole track, Whole kind) -> Whole {
  const Vector<ARRANGEMENT::TRACK::Lane> &lanes =
    TIMELINE::held().tracks[track].lanes;
  const Whole armed = CONTROL::laned();
  if (armed < lanes.size() && lanes[armed].kind == kind) return armed;
  for (Whole at = 0; at < lanes.size(); ++at)
    if (lanes[at].kind == kind) return at;
  return laned(track, kind);
}

void SOUND::COMMANDS::covered(
  Whole track, Whole lane, Whole opens, Whole closes) {
  Vector<ARRANGEMENT::TRACK::LANE::Clip> moved, deleted;
  TIMELINE::bump(track, lane, opens, closes, moved, deleted);
}

void SOUND::COMMANDS::land() {
  const CONTROL::Take &take = CONTROL::landed();
  const Whole track = CONTROL::driven();
  if (track >= TIMELINE::held().tracks.size()) return;
  const Vector<Lane> stood = TIMELINE::held().tracks[track].lanes;
  HISTORY::begin();
  LANDED::noted(take);
  landed(take);
  LANDED::curved(take);
  dialled(take);
  ::recorded(track, stood);
  HISTORY::end();
}

void SOUND::COMMANDS::LANDED::spared(const Edit &edit, Flag back) {
  if (edit.act == RESTORED)
    for (const Placement &one : edit.placements)
      if (back)
        TIMELINE::spare(one.track, one.lane, one.was);
      else
        TIMELINE::unspare(one.track, one.lane, one.was);
  if (edit.act != ACT) return;
  for (const Placement &one : edit.gone)
    if (back)
      TIMELINE::unspare(one.track, one.lane, one.span);
    else
      TIMELINE::spare(one.track, one.lane, one.span);
}
