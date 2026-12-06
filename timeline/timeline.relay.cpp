// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../score.hpp"
#include "timeline.internal.hpp"

namespace {
using namespace SOUND;
using ARRANGEMENT::TRACK::LANE::Clip;

constexpr Whole LEAST = 1;

struct Maps {
  const Vector<Tempo> &stood, &stands;
};

auto ruler(const Vector<Clip> &rulers, Whole stock) -> const Clip * {
  for (const Clip &one : rulers)
    if (one.stock == stock) return &one;
  return nullptr;
}

void relaid(
  Vector<Clip> &clips, Flag framed, const Vector<Clip> &rulers,
  const ::Maps &maps) {
  for (Clip &clip : clips) {
    const Clip *rules = framed ? ::ruler(rulers, clip.stock) : nullptr;
    const Whole closes =
      TIMELINE::crossed(clip.at + clip.frames, maps.stood, maps.stands);
    if (rules != nullptr)
      clip.from =
        TIMELINE::carried(*rules, clip.from, maps.stood, maps.stands);
    clip.at = TIMELINE::crossed(clip.at, maps.stood, maps.stands);
    clip.frames = std::max(std::max(closes, clip.at) - clip.at, ::LEAST);
  }
}

}  // namespace

void SOUND::TIMELINE::relay(
  const Vector<Tempo> &stood, const Vector<Tempo> &stands) {
  const Vector<Clip> rulers = ruling();
  for (ARRANGEMENT::Track &track : standing().tracks)
    for (ARRANGEMENT::TRACK::Lane &lane : track.lanes) {
      if (!musical(lane.kind)) continue;
      const Flag framed = lane.kind != KIND::NOTES;
      ::relaid(lane.clips, framed, rulers, {stood, stands});
      ::relaid(lane.outtakes, framed, rulers, {stood, stands});
    }
}

auto SOUND::TIMELINE::restate(
  Whole track, Whole lane, Whole placement,
  const ARRANGEMENT::TRACK::LANE::Clip &clip, Flag shelved) -> Flag {
  Vector<ARRANGEMENT::Track> &tracks = standing().tracks;
  if (track >= tracks.size() || lane >= tracks[track].lanes.size())
    return false;
  ARRANGEMENT::TRACK::Lane &held = tracks[track].lanes[lane];
  Vector<Clip> &clips = shelved ? held.outtakes : held.clips;
  if (placement >= clips.size() || clips[placement].stock != clip.stock)
    return false;
  clips[placement] = clip;
  return true;
}
