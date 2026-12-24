// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../timeline.hpp"
#include "views.automate.hpp"
#include "views.stamp.hpp"

namespace {
using namespace SOUND;

VIEWS::Stamp stamp;
Vector<Vector<String>> known;

auto fetched(Whole track, Whole lane) -> String {
  const Address drives = COMMANDS::AUTOMATE::driven(track, lane);
  return drives.node.empty() ? String() : COMMANDS::AUTOMATE::named(drives);
}

auto lanes() -> const Vector<Vector<String>> & {
  const VIEWS::Stamp now = VIEWS::stamped();
  if (now == ::stamp) return ::known;
  ::stamp = now;
  ::known.clear();
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  for (Whole track = 0; track < tracks.size(); ++track) {
    ::known.emplace_back();
    for (Whole lane = 0; lane < tracks[track].lanes.size(); ++lane)
      ::known.back().push_back(::fetched(track, lane));
  }
  return ::known;
}

}  // namespace

auto SOUND::VIEWS::AUTOMATE::said(Whole track, Whole lane) -> String {
  const Vector<Vector<String>> &all = ::lanes();
  if (track >= all.size() || lane >= all[track].size()) return {};
  return all[track][lane];
}

auto SOUND::VIEWS::AUTOMATE::titled(Whole track, Whole lane) -> String {
  const ARRANGEMENT::TRACK::Lane &one =
    TIMELINE::held().tracks[track].lanes[lane];
  return COMMANDS::called(one.name, one.kind, said(track, lane));
}
