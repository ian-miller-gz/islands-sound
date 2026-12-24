// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../score.hpp"
#include "timeline.internal.hpp"

namespace {
using namespace SOUND;

struct Clock {
  const Vector<Tempo> &tempos;
  Whole at = 0, base = 0, zero = 0;
  auto framed(Whole elapsed) const -> Whole {
    return at + SCORE::framed(base + elapsed, tempos) - zero;
  }
};

auto clocked(Whole at, const Vector<Tempo> &tempos) -> Clock {
  const Whole base = SCORE::pulsed(at, tempos);
  return {tempos, at, base, SCORE::framed(base, tempos)};
}

void sounded(
  Vector<TIMELINE::Sounding> &run, const Stock &stock, Whole track,
  const String &root, Whole lane, const ARRANGEMENT::TRACK::LANE::Clip &span,
  Whole from, Whole until, const Vector<Tempo> &tempos) {
  const Whole carried = INVENTORY::length(stock);
  const Whole closes = span.at + span.frames;
  const Whole ends = std::min(closes, until);
  const Flag turns = carried > 0 && SCORE::framed(carried, tempos) > 0;
  const Clock clock = clocked(span.at, tempos);
  for (const Note &note : stock.score.notes)
    for (Whole elapsed = TIMELINE::opened(note.at, span.from, carried);;
         elapsed += carried) {
      const Whole at = clock.framed(elapsed);
      if (at >= ends) break;
      const Whole lifts = std::min(clock.framed(elapsed + note.length), closes);
      if (at >= from)
        run.push_back(
          {track, root, lane, at, note.pitch, lifts - at, note.velocity});
      if (!turns) break;
    }
}

auto sooner(const TIMELINE::Sounding &one, const TIMELINE::Sounding &two)
  -> Flag {
  return one.at < two.at;
}

}  // namespace

auto SOUND::TIMELINE::roll(
  const Inventory &pool, Whole from, Whole frames, const Vector<Tempo> &tempos,
  const Vector<String> &claims) -> Vector<Sounding> {
  Vector<Sounding> run;
  const Whole until = from + frames;
  for (Whole index = 0; index < held().tracks.size(); ++index) {
    const ARRANGEMENT::Track &track = held().tracks[index];
    if (track.root.empty() || !claimed(claims, track.root)) continue;
    for (Whole lane = 0; lane < track.lanes.size(); ++lane) {
      const ARRANGEMENT::TRACK::Lane &stood = track.lanes[lane];
      if (stood.kind != KIND::NOTES) continue;
      for (Whole clip = 0; clip < stood.clips.size(); ++clip) {
        const ARRANGEMENT::TRACK::LANE::Clip &span = stood.clips[clip];
        if (span.stock < pool.stocks.size() && sounds({index, lane, clip}))
          ::sounded(
            run, pool.stocks[span.stock], index, track.root, lane, span, from,
            until, tempos);
      }
    }
  }
  std::stable_sort(run.begin(), run.end(), ::sooner);
  parted(run);
  return run;
}
