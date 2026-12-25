// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "timeline.derived.hpp"
#include "timeline.internal.hpp"
#include "timeline.excerpts.hpp"
#include "timeline.ratio.hpp"

namespace {
using namespace SOUND;

void stretched(
  Vector<TIMELINE::Laid> &run, Whole track, const String &root, Whole lane,
  const ARRANGEMENT::TRACK::LANE::Clip &span, Whole from, Whole until,
  const TIMELINE::Guarded &guards) {
  const TIMELINE::Derived source = TIMELINE::derived(span.stock, span);
  if (source.take == nullptr) return;
  const Take &take = *source.take;
  const Whole carried = take.lanes.empty() ? 0 : take.lanes[0].size();
  if (carried == 0) return;
  const Whole ends = std::min(span.at + span.frames, until);
  for (Whole begins = std::max(span.at, from); begins < ends;) {
    const Whole reads = TIMELINE::wrapped(
      TIMELINE::RATIO::lasting(span, span.from), begins - span.at, carried);
    const Whole length = std::min(ends - begins, carried - reads);
    run.push_back(
      {track, root, lane, begins - from, length,
       TIMELINE::excerpts(
         take, span, {begins - span.at, reads, carried}, guards, length),
       take.lanes.mark()});
    begins += length;
  }
}

void appended(Vector<Vector<Float>> &lanes, const Excerpt &excerpt) {
  for (Whole lane = 0; lane < lanes.size() && lane < excerpt.lanes.size();
       ++lane) {
    const auto from = excerpt.lanes[lane].begin() + excerpt.from;
    lanes[lane].insert(lanes[lane].end(), from, from + excerpt.frames);
  }
}

auto sooner(const TIMELINE::Laid &one, const TIMELINE::Laid &two) -> Flag {
  return one.at < two.at;
}

auto heard(
  const Inventory &pool, const ARRANGEMENT::TRACK::LANE::Clip &clip,
  const TIMELINE::Guarded &ends) -> Vector<Vector<Float>> {
  if (clip.stock >= pool.stocks.size()) return {};
  Vector<TIMELINE::Laid> run;
  ::stretched(run, NONE, {}, 0, clip, clip.at, clip.at + clip.frames, ends);
  if (run.empty()) return {};
  Vector<Vector<Float>> lanes(run.front().excerpts.front().lanes.size());
  for (const TIMELINE::Laid &part : run)
    for (const Excerpt &excerpt : part.excerpts) ::appended(lanes, excerpt);
  return lanes;
}

}  // namespace

auto SOUND::TIMELINE::sounded(
  const Inventory &pool, const ARRANGEMENT::TRACK::LANE::Clip &clip)
  -> Vector<Vector<Float>> {
  return ::heard(pool, clip, {});
}

auto SOUND::TIMELINE::sounded(
  const Inventory &pool, const Vector<ARRANGEMENT::TRACK::LANE::Clip> &clips,
  Whole clip) -> Vector<Vector<Float>> {
  const ARRANGEMENT::TRACK::LANE::Clip &own = clips[clip];
  Flag first = true, last = true;
  for (const ARRANGEMENT::TRACK::LANE::Clip &one : clips) {
    first = first && own.at <= one.at;
    last = last && own.at + own.frames >= one.at + one.frames;
  }
  const Guarded ends = guarded(clips, clip);
  return ::heard(pool, own, {ends.head && !first, ends.tail && !last});
}

auto SOUND::TIMELINE::lay(
  const Inventory &pool, Whole from, Whole frames, const Vector<String> &claims)
  -> Vector<Laid> {
  Vector<Laid> run;
  const Whole until = from + frames;
  for (Whole index = 0; index < held().tracks.size(); ++index) {
    const ARRANGEMENT::Track &track = held().tracks[index];
    if (track.root.empty() || !claimed(claims, track.root)) continue;
    for (Whole lane = 0; lane < track.lanes.size(); ++lane) {
      const ARRANGEMENT::TRACK::Lane &stood = track.lanes[lane];
      if (stood.kind != KIND::AUDIO) continue;
      for (Whole clip = 0; clip < stood.clips.size(); ++clip)
        if (
          stood.clips[clip].stock < pool.stocks.size() &&
          sounds({index, lane, clip}))
          ::stretched(
            run, index, track.root, lane, stood.clips[clip], from, until,
            guarded(stood.clips, clip));
    }
  }
  std::stable_sort(run.begin(), run.end(), ::sooner);
  return run;
}
