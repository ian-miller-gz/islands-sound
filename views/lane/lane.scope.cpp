// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../../timeline.hpp"
#include "lane.internal.hpp"

namespace {
using namespace SOUND;
namespace LANE = SOUND::VIEWS::LANE;

Vector<std::pair<String, String>> once;

auto entered(const LANE::Sight &entry) -> Flag {
  return entry.zoom.value > LANE::UNSEEN;
}

}  // namespace

auto SOUND::VIEWS::LANE::visited(const Face &one) -> Flag {
  return std::ranges::find(::once, std::pair{one.key(), one.lane}) !=
         ::once.end();
}

auto SOUND::VIEWS::LANE::lane(const Face &one)
  -> const ARRANGEMENT::TRACK::Lane * {
  for (const ARRANGEMENT::Track &track : TIMELINE::held().tracks)
    for (Whole lane = 0; lane < track.lanes.size(); ++lane)
      if (owns(one, track) && keyed(track, lane) == one.lane)
        return &track.lanes[lane];
  return nullptr;
}

void SOUND::VIEWS::LANE::scope(Face &one, Whole clip) {
  if (!visited(one) && (clip != NONE || scoped(one) != NONE))
    ::once.emplace_back(one.key(), one.lane);
  if (clip == NONE) return unscope(one);
  if (!::entered(one.entry)) one.entry = {one.pan, one.zoom};
  one.clip = clip;
  pin(one, clip);
}

auto SOUND::VIEWS::LANE::scope(Whole clip) -> Flag {
  Face *one = held();
  if (one == nullptr) return false;
  const ARRANGEMENT::TRACK::Lane *row = lane(*one);
  if (clip != NONE && (row == nullptr || clip >= row->clips.size()))
    return false;
  scope(*one, clip);
  ATTENTION::viewed().clip = clip;
  return true;
}

void SOUND::VIEWS::LANE::unscope(Face &one) {
  one.clip = NONE;
  unpin(one);
  if (!::entered(one.entry)) return;
  one.pan = one.entry.pan;
  one.zoom = one.entry.zoom;
}

void SOUND::VIEWS::LANE::unscope(const Mark &mark) { unscope(faced(mark)); }

auto SOUND::VIEWS::LANE::scoped(const Mark &mark) -> Whole {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (mark.track >= tracks.size()) return NONE;
  const ARRANGEMENT::Track &track = tracks[mark.track];
  if (mark.lane >= track.lanes.size()) return NONE;
  for (const Face &one : records())
    if (owns(one, track) && one.lane == keyed(track, mark.lane))
      return one.clip;
  return NONE;
}

auto SOUND::VIEWS::LANE::GET::scoped() -> const Clip * {
  const Face *one = held();
  const Whole clip = one == nullptr ? NONE : scoped(*one);
  if (clip == NONE) return nullptr;
  const ARRANGEMENT::TRACK::Lane *row = lane(*one);
  if (row == nullptr || clip >= row->clips.size()) return nullptr;
  return &row->clips[clip];
}

auto SOUND::VIEWS::LANE::GET::admitted(Whole at) -> Flag {
  const Clip *clip = scoped();
  return clip == nullptr || (at >= clip->at && at < clip->at + clip->frames);
}
