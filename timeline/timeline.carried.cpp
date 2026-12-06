// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "../score.hpp"
#include "timeline.internal.hpp"

namespace {
using namespace SOUND;
using ARRANGEMENT::TRACK::LANE::Clip;

auto scaled(Whole frames, const Vector<Tempo> &stood,
            const Vector<Tempo> &stands) -> Whole {
  const double was = SCORE::paced(stood), now = SCORE::paced(stands);
  if (now <= 0.0) return frames;
  return Whole(std::llround(double(frames) * was / now));
}

auto less(Whole from, Whole by) -> Whole { return from > by ? from - by : 0; }

}  // namespace

auto SOUND::TIMELINE::musical(Whole kind) -> Flag {
  return kind == KIND::NOTES || kind == KIND::CONTROL ||
         kind == KIND::PROGRAM || kind == KIND::LOGIC;
}

auto SOUND::TIMELINE::crossed(
  Whole frame, const Vector<Tempo> &stood,
  const Vector<Tempo> &stands) -> Whole {
  Whole pulse = SCORE::pulsed(frame, stood);
  if (pulse > 0 && SCORE::framed(pulse, stood) > frame) pulse -= 1;
  const Whole base = SCORE::framed(pulse, stood);
  const Whole laid = SCORE::framed(pulse, stands);
  if (frame <= base) return laid;
  const Whole was = SCORE::framed(pulse + 1, stood) - base;
  const Whole now = SCORE::framed(pulse + 1, stands) - laid;
  if (was == 0) return laid + (frame - base);
  return laid + ((frame - base) * now + was / 2) / was;
}

auto SOUND::TIMELINE::carried(
  const ARRANGEMENT::TRACK::LANE::Clip &clip, Whole offset,
  const Vector<Tempo> &stood, const Vector<Tempo> &stands) -> Whole {
  const Whole head = crossed(clip.at, stood, stands);
  const Whole from =
    clip.at >= clip.from
      ? head - crossed(clip.at - clip.from, stood, stands)
      : ::scaled(clip.from, stood, stands);
  if (offset >= clip.from)
    return from + crossed(clip.at + offset - clip.from, stood, stands) - head;
  const Whole back = clip.from - offset;
  if (clip.at < back) return ::scaled(offset, stood, stands);
  return ::less(from, head - crossed(clip.at - back, stood, stands));
}

auto SOUND::TIMELINE::ruling() -> Vector<ARRANGEMENT::TRACK::LANE::Clip> {
  Vector<Clip> rulers;
  const auto ruled = [&rulers](const Vector<Clip> &clips) {
    for (const Clip &one : clips) {
      Flag stands = one.stock == NONE;
      for (const Clip &held : rulers) stands = stands || held.stock == one.stock;
      if (!stands) rulers.push_back(one);
    }
  };
  for (Whole shelf = 0; shelf < 2; ++shelf)
    for (const ARRANGEMENT::Track &track : held().tracks)
      for (const ARRANGEMENT::TRACK::Lane &lane : track.lanes)
        if (musical(lane.kind) && lane.kind != KIND::NOTES)
          ruled(shelf == 0 ? lane.clips : lane.outtakes);
  return rulers;
}

auto SOUND::TIMELINE::shelved(Whole track, Whole lane)
  -> Vector<ARRANGEMENT::TRACK::LANE::Clip> {
  const Vector<ARRANGEMENT::Track> &tracks = held().tracks;
  if (track >= tracks.size() || lane >= tracks[track].lanes.size()) return {};
  return tracks[track].lanes[lane].outtakes;
}
