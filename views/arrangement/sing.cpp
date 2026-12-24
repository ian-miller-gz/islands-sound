// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../commands.hpp"
#include "../../kind.hpp"
#include "../../timeline.hpp"
#include "../lane/lane.mark.hpp"
#include "acts.internal.hpp"
#include "arrangement.opened.hpp"
#include "choice.internal.hpp"
#include "tracks.internal.hpp"

namespace {
using namespace SOUND;

auto boxed(const COMMANDS::SING::Seat &seat) -> Whole {
  Whole row = 0;
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  for (Whole track = 0; track < tracks.size(); ++track)
    for (Whole lane = 0; lane < tracks[track].lanes.size(); ++lane) {
      if (track == seat.track && lane == seat.lane) return row + seat.placement;
      row += tracks[track].lanes[lane].clips.size();
    }
  return NONE;
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::BOX::singable(Whole row) -> Flag {
  return boxes()[row].kind == KIND::AUDIO;
}

void SOUND::VIEWS::ARRANGEMENT::BOX::sing(Whole row) {
  const Box &box = boxes()[row];
  COMMANDS::SING::begin({box.track, box.lane, box.placement});
}

void SOUND::VIEWS::ARRANGEMENT::sung() {
  const COMMANDS::SING::Seat seat = COMMANDS::SING::landed();
  if (seat.placement == NONE) return;
  if (const Whole row = ::boxed(seat); row != NONE) choosing({row});
  GUI::set(document(), TRACKS::ROWS, GUI::Cursor{seat.track});
  LANE::mark(seat.track, seat.lane);
}
