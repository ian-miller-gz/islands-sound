// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string>

#include "timeline.internal.hpp"
#include "timeline.lanes.hpp"

namespace {
using namespace SOUND;
using Lane = ARRANGEMENT::TRACK::Lane;

auto reached(Whole index) -> ARRANGEMENT::Track * {
  Arrangement &stage = TIMELINE::standing();
  return index < stage.tracks.size() ? &stage.tracks[index] : nullptr;
}

auto lowest(const ARRANGEMENT::Track &track, Whole kind) -> Whole {
  if (!KIND::channelled(kind)) return NONE;
  for (Whole channel = 0; channel < KIND::CHANNELS; ++channel)
    if (std::ranges::none_of(track.lanes, [&](const Lane &lane) {
          return lane.kind == kind && lane.channel == channel;
        }))
      return channel;
  return KIND::CHANNELS - 1;
}

}  // namespace

auto SOUND::TIMELINE::stamped(const ARRANGEMENT::Track &track, Whole kind)
  -> String {
  const String word = String(KIND::spoken(kind));
  for (Whole count = 1;; ++count) {
    const String said = count == 1 ? word : word + std::to_string(count);
    Flag worn = false;
    for (const Lane &lane : track.lanes) worn = worn || lane.name == said;
    if (!worn) return said;
  }
}

void SOUND::TIMELINE::born(ARRANGEMENT::Track &track) {
  for (Lane &lane : track.lanes)
    if (lane.channel == ARRANGEMENT::TRACK::LANE::UNSTATED)
      lane.channel = ::lowest(track, lane.kind);
}

auto SOUND::TIMELINE::lane(Whole track, Whole kind) -> Whole {
  ARRANGEMENT::Track *held = ::reached(track);
  if (held == nullptr || kind > KIND::DATA) return NONE;
  held->lanes.push_back(
    {.kind = kind,
     .name = stamped(*held, kind),
     .channel = ::lowest(*held, kind)});
  return held->lanes.size() - 1;
}

auto SOUND::TIMELINE::unlane(Whole track, Whole lane) -> Flag {
  ARRANGEMENT::Track *held = ::reached(track);
  if (held == nullptr || lane >= held->lanes.size()) return false;
  held->lanes.erase(held->lanes.begin() + lane);
  return true;
}

auto SOUND::TIMELINE::channel(Whole track, Whole lane, Whole channel) -> Flag {
  ARRANGEMENT::Track *held = ::reached(track);
  if (held == nullptr || lane >= held->lanes.size()) return false;
  Lane &laned = held->lanes[lane];
  if (!KIND::channelled(laned.kind)) return false;
  if (channel != NONE && channel >= KIND::CHANNELS) return false;
  laned.channel = channel;
  return true;
}

auto SOUND::TIMELINE::force(Whole track, Whole lane, const Force &force)
  -> Flag {
  ARRANGEMENT::Track *held = ::reached(track);
  if (held == nullptr || lane >= held->lanes.size()) return false;
  Lane &laned = held->lanes[lane];
  if (laned.kind != KIND::NOTES || !ranged(force)) return false;
  laned.force = force;
  return true;
}
