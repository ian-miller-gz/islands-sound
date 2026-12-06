// SPDX-License-Identifier: AGPL-3.0-or-later
#include "timeline.colour.hpp"
#include "timeline.internal.hpp"

auto SOUND::TIMELINE::bus(const String &name) -> Whole {
  if (name.empty()) return NONE;
  Vector<ARRANGEMENT::Track> &tracks = standing().tracks;
  tracks.push_back({.name = name, .bus = true});
  const Whole index = tracks.size() - 1;
  lane(index, KIND::AUDIO);
  painted();
  return index;
}

auto SOUND::TIMELINE::bus(Whole track, Flag on) -> Flag {
  Vector<ARRANGEMENT::Track> &tracks = standing().tracks;
  if (track >= tracks.size()) return false;
  tracks[track].bus = on;
  return true;
}
