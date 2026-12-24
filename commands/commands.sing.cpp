// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../commands.hpp"
#include "../inventory.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "commands.sing.hpp"

namespace {
using namespace SOUND;
using ARRANGEMENT::TRACK::LANE::Clip;
using COMMANDS::SING::Seat;

struct Held {
  Seat seat;
  String root;
  Clip clip;
  Flag asked = false, read = false;
  MELODY::Line line;
};

Held clip;

auto spanned(const Seat &seat) -> const Clip * {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (seat.track >= tracks.size()) return nullptr;
  const Vector<ARRANGEMENT::TRACK::Lane> &lanes = tracks[seat.track].lanes;
  if (seat.lane >= lanes.size() || lanes[seat.lane].kind != KIND::AUDIO)
    return nullptr;
  const Vector<Clip> &clips = lanes[seat.lane].clips;
  return seat.placement < clips.size() ? &clips[seat.placement] : nullptr;
}

auto stands() -> Flag {
  const Clip *now = ::spanned(::clip.seat);
  return now != nullptr && now->stock == ::clip.clip.stock &&
         now->at == ::clip.clip.at && now->from == ::clip.clip.from &&
         now->frames == ::clip.clip.frames && now->ratio == ::clip.clip.ratio &&
         now->cents == ::clip.clip.cents &&
         TIMELINE::held().tracks[::clip.seat.track].root == ::clip.root;
}

void ask() {
  if (!MELODY::DESK::idle()) return;
  if (TIMELINE::derived(::clip.clip.stock, ::clip.clip).pending) return;
  ::clip.asked =
    MELODY::DESK::begin(TIMELINE::sounded(INVENTORY::held(), ::clip.clip));
}

}  // namespace

auto SOUND::COMMANDS::SING::begin(const Seat &seat) -> Flag {
  cancel();
  const Clip *found = ::spanned(seat);
  if (found == nullptr) return false;
  ::clip.seat = seat;
  ::clip.clip = *found;
  ::clip.root = TIMELINE::held().tracks[seat.track].root;
  return true;
}

void SOUND::COMMANDS::SING::tend() {
  if (!held()) return;
  if (!::stands()) return cancel();
  if (!::clip.asked) return ::ask();
  if (!::clip.read) ::clip.read = MELODY::DESK::ended(::clip.line);
}

void SOUND::COMMANDS::SING::cancel() {
  if (::clip.asked && !::clip.read) MELODY::DESK::cancel();
  ::clip = {};
}

auto SOUND::COMMANDS::SING::held() -> Flag { return ::clip.seat.track != NONE; }

auto SOUND::COMMANDS::SING::seat() -> Seat { return ::clip.seat; }

auto SOUND::COMMANDS::SING::read() -> const MELODY::Line * {
  return ::clip.read ? &::clip.line : nullptr;
}

auto SOUND::COMMANDS::SING::done() -> Whole {
  return ::clip.asked ? MELODY::DESK::done() : 0;
}

auto SOUND::COMMANDS::SING::place() -> MELODY::Place {
  const Setting &song = TRANSPORT::held();
  return {
    .at = ::clip.clip.at,
    .frames = ::clip.clip.frames,
    .tempos = song.tempos,
    .keys = song.keys};
}
