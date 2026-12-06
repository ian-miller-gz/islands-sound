// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <sstream>

#include "session.store.internal.hpp"
#include "session.store.span.hpp"

using namespace SOUND;

auto SOUND::SESSION::rest(std::istringstream &line) -> String {
  String name;
  std::getline(line >> std::ws, name);
  return name;
}

auto SOUND::SESSION::written(const Arrangement &tracks) -> String {
  String text;
  for (const ARRANGEMENT::Track &track : tracks.tracks) {
    text += std::format("t {}\n", track.name);
    if (track.bus) text += "b\n";
    if (!track.root.empty()) text += std::format("k {}\n", track.root);
    if (track.colour != NONE) text += std::format("c {}\n", track.colour);
    text += hushed(track, {});
    for (const ARRANGEMENT::TRACK::Lane &lane : track.lanes) {
      text += std::format("l {} {}\n", lane.kind, lane.name) +
              hushed(lane, {}) + channelled(lane, {}) + forced(lane, {});
      if (!lane.map.empty()) text += std::format("m {}\n", lane.map);
      for (const ARRANGEMENT::TRACK::LANE::Clip &span : lane.clips)
        text += std::format("p {}\n", spanned(span)) + tuned(span);
      for (const ARRANGEMENT::TRACK::LANE::Clip &span : lane.outtakes)
        text += std::format("o {}\n", spanned(span)) + tuned(span);
    }
  }
  return text;
}
