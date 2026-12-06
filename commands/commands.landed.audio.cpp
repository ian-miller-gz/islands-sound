// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../control.hpp"
#include "../inventory.hpp"
#include "../kind.hpp"
#include "../timeline.hpp"
#include "commands.internal.hpp"
#include "commands.landed.hpp"

namespace {
using namespace SOUND;

struct Landing {
  Whole lane = 0, at = 0;
  Vector<Vector<Float>> lanes;
};

auto laned(Whole track, Whole lane) -> Whole {
  const Vector<ARRANGEMENT::TRACK::Lane> &lanes =
    TIMELINE::held().tracks[track].lanes;
  if (lane < lanes.size() && lanes[lane].kind == KIND::AUDIO) return lane;
  return COMMANDS::landing(track, KIND::AUDIO);
}

auto onto(Vector<Landing> &landings, Whole lane, Whole at) -> Landing & {
  for (Landing &held : landings)
    if (held.lane == lane && held.at == at) return held;
  landings.push_back({.lane = lane, .at = at});
  return landings.back();
}

auto heard(const CONTROL::Take &take, Whole pass) -> Vector<Vector<Float>> {
  const Whole size = take.heard[0].size();
  const Whole opens = std::max(take.passes[pass].elapsed, take.lead);
  const Whole closes = std::max(CONTROL::ended(take, pass), take.lead);
  const Whole from = std::min(opens - take.lead, size);
  const Whole to = pass + 1 < take.passes.size()
                     ? std::min(closes - take.lead, size)
                     : size;
  Vector<Vector<Float>> lanes;
  for (const Vector<Float> &channel : take.heard) {
    lanes.emplace_back(pass == 0 ? take.lead : 0, 0.0f);
    lanes.back().insert(
      lanes.back().end(), channel.begin() + Integer(from),
      channel.begin() + Integer(std::max(from, to)));
  }
  return lanes;
}

void summed(Vector<Vector<Float>> &into, const Vector<Vector<Float>> &from) {
  if (into.size() < from.size()) into.resize(from.size());
  for (Whole channel = 0; channel < from.size(); ++channel) {
    if (into[channel].size() < from[channel].size())
      into[channel].resize(from[channel].size(), 0.0f);
    for (Whole frame = 0; frame < from[channel].size(); ++frame)
      into[channel][frame] += from[channel][frame];
  }
}

auto mixed(const CONTROL::Take &take, Whole track) -> Vector<Landing> {
  Vector<Landing> landings;
  if (!take.heard.empty() && !take.heard[0].empty()) {
    const Whole lane = COMMANDS::landing(track, KIND::AUDIO);
    for (Whole pass = 0; pass < take.passes.size(); ++pass)
      ::summed(
        ::onto(landings, lane, take.passes[pass].at).lanes,
        ::heard(take, pass));
  }
  for (const CONTROL::Crossed &crossed : take.tapped)
    ::summed(
      ::onto(landings, ::laned(track, crossed.lane), crossed.at).lanes,
      crossed.lanes);
  return landings;
}

void land(Whole track, const Landing &fall) {
  if (fall.lanes.empty() || fall.lanes[0].empty()) return;
  const Whole stock = INVENTORY::add(
    std::format(COMMANDS::LANDED::NAMED, INVENTORY::held().stocks.size()),
    KIND::AUDIO);
  if (stock == NONE) return;
  INVENTORY::take(stock, fall.lanes);
  const Whole frames = fall.lanes[0].size();
  COMMANDS::covered(track, fall.lane, fall.at, fall.at + frames);
  TIMELINE::place(
    INVENTORY::held(), track, fall.lane,
    {.stock = stock, .at = fall.at, .from = 0, .frames = frames});
}

}  // namespace

void SOUND::COMMANDS::landed(const CONTROL::Take &take) {
  const Whole track = CONTROL::driven();
  if (track >= TIMELINE::held().tracks.size()) return;
  for (const Landing &fall : ::mixed(take, track)) ::land(track, fall);
}
