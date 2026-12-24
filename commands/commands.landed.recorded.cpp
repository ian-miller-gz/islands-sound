// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../history.hpp"
#include "../timeline.hpp"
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

}  // namespace

auto SOUND::COMMANDS::LANDED::recorded(Whole track, const Vector<Lane> &stood)
  -> Flag {
  const Vector<Lane> &stands = TIMELINE::held().tracks[track].lanes;
  Edit edit = {.act = String(COMMANDS::LANDED::ACT)};
  for (Whole lane = 0; lane < stands.size(); ++lane) {
    const Vector<Clip> before =
      lane < stood.size() ? stood[lane].clips : Vector<Clip>();
    ::parted(edit.gone, track, lane, before, stands[lane].clips);
    ::parted(edit.placements, track, lane, stands[lane].clips, before);
    const Vector<Placement> shelved = COMMANDS::LANDED::shelved(
      track, lane, lane < stood.size() ? stood[lane].outtakes : Vector<Clip>());
    edit.shelved.insert(edit.shelved.end(), shelved.begin(), shelved.end());
  }
  if (edit.gone.empty() && edit.placements.empty()) return false;
  HISTORY::record(edit);
  HISTORY::act(COMMANDS::LANDED::ACT);
  return true;
}
