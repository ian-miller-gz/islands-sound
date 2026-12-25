// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../contour.hpp"
#include "../inventory.hpp"
#include "commands.tune.hpp"

namespace {
using namespace SOUND;
using ARRANGEMENT::TRACK::LANE::Clip;

struct Asked {
  Whole track = NONE, lane = NONE, placement = NONE;
  Clip clip;
  Float strength = 0.0f;
};

Asked asked;

auto placed(Whole track, Whole lane, Whole placement) -> const Clip * {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (track >= tracks.size() || lane >= tracks[track].lanes.size())
    return nullptr;
  const Vector<Clip> &clips = tracks[track].lanes[lane].clips;
  return placement < clips.size() ? &clips[placement] : nullptr;
}

auto stands() -> Flag {
  const Clip *now = ::placed(::asked.track, ::asked.lane, ::asked.placement);
  return now != nullptr && now->stock == ::asked.clip.stock &&
         now->at == ::asked.clip.at && now->from == ::asked.clip.from &&
         now->frames == ::asked.clip.frames &&
         now->ratio == ::asked.clip.ratio && now->cents == ::asked.clip.cents;
}

}  // namespace

auto SOUND::COMMANDS::TUNE::sourced(const Clip &clip) -> CONTOUR::DESK::Source {
  const Vector<Stock> &stocks = INVENTORY::held().stocks;
  if (clip.stock >= stocks.size()) return {};
  const Take &take = stocks[clip.stock].take;
  return {take.lanes, clip.ratio, clip.cents, take.unread};
}

void SOUND::COMMANDS::TUNE::ask(
  Whole track, Whole lane, Whole placement, Float strength) {
  const Clip *clip = ::placed(track, lane, placement);
  if (clip != nullptr) ::asked = {track, lane, placement, *clip, strength};
}

auto SOUND::COMMANDS::TUNE::asked(Whole track, Whole lane, Whole placement)
  -> Flag {
  return track != NONE && track == ::asked.track && lane == ::asked.lane &&
         placement == ::asked.placement;
}

void SOUND::COMMANDS::TUNE::cancel() { ::asked = {}; }

void SOUND::COMMANDS::TUNE::tend() {
  if (::asked.track == NONE) return;
  if (!::stands()) return cancel();
  if (CONTOUR::DESK::found(sourced(::asked.clip)) == nullptr) return;
  tuned(::asked.track, ::asked.lane, ::asked.placement, ::asked.strength);
  cancel();
}
