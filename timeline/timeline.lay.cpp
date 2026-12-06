// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "timeline.derived.hpp"
#include "timeline.internal.hpp"

namespace {
using namespace SOUND;

void copied(
  Vector<TIMELINE::Laid> &run, const Take &take, Whole track,
  const String &root, Whole lane, Whole at, Whole reads, Whole length) {
  TIMELINE::Laid stretch = {
    .track = track, .root = root, .lane = lane, .at = at, .lanes = {}};
  for (const Vector<Float> &channel : take.lanes)
    stretch.lanes.push_back(
      {channel.begin() + reads, channel.begin() + reads + length});
  run.push_back(std::move(stretch));
}

auto offset(const ARRANGEMENT::TRACK::LANE::Clip &span) -> Whole {
  if (span.ratio == ARRANGEMENT::TRACK::LANE::Clip{}.ratio) return span.from;
  return Whole(std::lround(std::max(Float(span.from) * span.ratio, 0.0f)));
}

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
    const Whole reads =
      TIMELINE::wrapped(::offset(span), begins - span.at, carried);
    const Whole length = std::min(ends - begins, carried - reads);
    ::copied(run, take, track, root, lane, begins - from, reads, length);
    TIMELINE::fade(run.back(), span, begins - span.at);
    TIMELINE::guard(
      run.back(), span, {begins - span.at, reads, carried}, guards);
    begins += length;
  }
}

auto sooner(const TIMELINE::Laid &one, const TIMELINE::Laid &two) -> Flag {
  return one.at < two.at;
}

}  // namespace

auto SOUND::TIMELINE::sounded(
  const Inventory &pool,
  const ARRANGEMENT::TRACK::LANE::Clip &clip) -> Vector<Vector<Float>> {
  if (clip.stock >= pool.stocks.size()) return {};
  Vector<Laid> run;
  ::stretched(run, NONE, {}, 0, clip, clip.at, clip.at + clip.frames, {});
  if (run.empty()) return {};
  Vector<Vector<Float>> lanes(run.front().lanes.size());
  for (const Laid &part : run)
    for (Whole lane = 0; lane < lanes.size() && lane < part.lanes.size();
         ++lane)
      lanes[lane].insert(
        lanes[lane].end(), part.lanes[lane].begin(), part.lanes[lane].end());
  return lanes;
}

auto SOUND::TIMELINE::lay(
  const Inventory &pool, Whole from, Whole frames,
  const Vector<String> &claims) -> Vector<Laid> {
  Vector<Laid> run;
  const Whole until = from + frames;
  for (Whole index = 0; index < held().tracks.size(); ++index) {
    const ARRANGEMENT::Track &track = held().tracks[index];
    if (track.root.empty() || !claimed(claims, track.root)) continue;
    for (Whole lane = 0; lane < track.lanes.size(); ++lane) {
      const ARRANGEMENT::TRACK::Lane &stood = track.lanes[lane];
      if (stood.kind != KIND::AUDIO) continue;
      for (Whole clip = 0; clip < stood.clips.size(); ++clip)
        if (stood.clips[clip].stock < pool.stocks.size())
          ::stretched(
            run, index, track.root, lane, stood.clips[clip], from, until,
            guarded(stood.clips, clip));
    }
  }
  std::stable_sort(run.begin(), run.end(), ::sooner);
  return run;
}
