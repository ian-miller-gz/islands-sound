// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../inventory.hpp"
#include "../../kind.hpp"
#include "../../text.hpp"
#include "../../timeline.hpp"
#include "../arranger/arranger.face.hpp"
#include "../lane/lane.face.hpp"
#include "../views.attention.hpp"
#include "trace.face.hpp"

namespace {
using namespace SOUND;
namespace ATTENTION = SOUND::VIEWS::ATTENTION;
using ATTENTION::Mark;

auto slot(Whole region) -> ATTENTION::Slot & {
  return ATTENTION::get(ATTENTION::held(region));
}

auto kinded(const ARRANGEMENT::Track &track, Whole lane, Whole kind) -> Flag {
  return lane < track.lanes.size() && track.lanes[lane].kind == kind;
}

auto marked(ATTENTION::Slot &one) -> Mark {
  const Whole track = ATTENTION::attended(one);
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (track >= tracks.size() || one.mark.kind == NONE) return {};
  const Mark &held = one.mark;
  if (held.track == track && ::kinded(tracks[track], held.lane, held.kind))
    return held;
  for (Whole lane = 0; lane < tracks[track].lanes.size(); ++lane)
    if (::kinded(tracks[track], lane, held.kind))
      return {track, lane, held.kind};
  return {};
}

auto named(const ARRANGEMENT::TRACK::Lane &lane) -> String {
  return lane.name.empty() ? TEXT::get(KIND::shown(lane.kind)) : lane.name;
}

auto clipped(const ARRANGEMENT::Track &track, const Mark &mark) -> String {
  const Whole clip = mark.lane == NONE ? NONE : VIEWS::LANE::scoped(mark);
  if (clip == NONE || clip >= track.lanes[mark.lane].clips.size()) return {};
  return TIMELINE::called(
    INVENTORY::held(), track.lanes[mark.lane].clips[clip]);
}

}  // namespace

auto SOUND::VIEWS::TRACE::crumbs(Whole region) -> Vector<String> {
  ATTENTION::Slot &one = ::slot(region);
  const Whole track = ATTENTION::attended(one);
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (track >= tracks.size()) return {};
  Vector<String> parts = {tracks[track].name};
  const Mark mark = ::marked(one);
  if (mark.lane != NONE)
    parts.push_back(::named(tracks[track].lanes[mark.lane]));
  const String clip = ::clipped(tracks[track], mark);
  if (!clip.empty()) parts.push_back(clip);
  const String node = ATTENTION::aimed(one);
  if (!node.empty()) parts.push_back(node);
  return parts;
}

void SOUND::VIEWS::TRACE::enter(Whole region, Whole crumb) {
  ATTENTION::Slot &one = ::slot(region);
  const Whole track = ATTENTION::attended(one);
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (track >= tracks.size()) return;
  const Mark mark = ::marked(one);
  const Flag clipped = !::clipped(tracks[track], mark).empty();
  if (crumb == 0) {
    ARRANGER::session(region);
    return;
  }
  if (mark.lane == NONE || crumb > (clipped ? 2 : 1)) return;
  if (crumb == 1) unscope(region);
  ARRANGER::edit(region, track, mark.lane);
}

void SOUND::VIEWS::TRACE::unscope(Whole region) {
  ATTENTION::Slot &one = ::slot(region);
  const Mark mark = ::marked(one);
  if (mark.lane == NONE) return;
  LANE::unscope(mark);
  one.clip = NONE;
}
