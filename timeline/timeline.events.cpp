// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <tuple>

#include "timeline.events.hpp"

namespace {
using namespace SOUND;
using ARRANGEMENT::TRACK::LANE::Clip;

struct Window {
  Whole track = NONE, lane = 0, from = 0, to = 0;
};

void gathered(
  Vector<TIMELINE::Crossed> &run, const Stock &stock, const Clip &span,
  const Window &window) {
  for (const Event &event : stock.events) {
    if (event.at < span.from || event.at - span.from >= span.frames) continue;
    const Whole at = span.at + event.at - span.from;
    if (at >= window.from && at < window.to)
      run.push_back({window.track, window.lane, at, event});
  }
}

void laned(
  Vector<TIMELINE::Crossed> &run, const Inventory &pool,
  const ARRANGEMENT::TRACK::Lane &stood, const Window &window) {
  if (stood.kind != KIND::LOGIC) return;
  for (const Clip &span : stood.clips)
    if (span.stock < pool.stocks.size())
      ::gathered(run, pool.stocks[span.stock], span, window);
}

auto sooner(const TIMELINE::Crossed &one, const TIMELINE::Crossed &two)
  -> Flag {
  return std::tie(one.at, one.track, one.lane) <
         std::tie(two.at, two.track, two.lane);
}

}  // namespace

auto SOUND::TIMELINE::crossed(const Inventory &pool, Whole from, Whole to)
  -> Vector<Crossed> {
  Vector<Crossed> run;
  if (to <= from) return run;
  const Vector<ARRANGEMENT::Track> &tracks = held().tracks;
  for (Whole track = 0; track < tracks.size(); ++track)
    for (Whole lane = 0; lane < tracks[track].lanes.size(); ++lane)
      ::laned(run, pool, tracks[track].lanes[lane], {track, lane, from, to});
  std::stable_sort(run.begin(), run.end(), ::sooner);
  return run;
}
