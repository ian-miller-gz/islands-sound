// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "journal.internal.hpp"

namespace {
using namespace SOUND;
using JOURNAL::Run;
using Lanes = Vector<Vector<Float>>;

void opened(Lanes &lanes, Whole stood, Whole opens) {
  for (Vector<Float> &lane : lanes) {
    if (opens < stood) {
      lane.insert(lane.begin(), stood - opens, 0.0f);
      continue;
    }
    const Whole gone = std::min(opens - stood, lane.size());
    lane.erase(lane.begin(), lane.begin() + Integer(gone));
  }
}

auto stands(const Run &run, Whole at) -> Flag {
  return !run.lanes.empty() && run.at <= at &&
         at < run.at + run.lanes[0].size();
}

}  // namespace

void SOUND::JOURNAL::opened(Reel &reel, const Opening &opening, Whole from) {
  if (reel.sound.heard.empty()) reel.from = from;
  ::opened(reel.sound.heard, reel.from, from);
  std::erase_if(reel.sound.mixed, [&](const Run &run) {
    return !::stands(run, opening.at);
  });
  for (Run &run : reel.sound.mixed) {
    ::opened(run.lanes, run.at, opening.at);
    run.at = opening.at;
  }
  reel.running = true;
  reel.from = from;
  reel.at = opening.at;
  reel.kept = 0;
  reel.marks.clear();
}
