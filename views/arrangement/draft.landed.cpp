// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../history.hpp"
#include "../../inventory.hpp"
#include "../../kind.hpp"
#include "../../score.hpp"
#include "../../timeline.hpp"
#include "../../transport.hpp"
#include "../views.kinds.hpp"
#include "draft.internal.hpp"
#include "ruler.internal.hpp"
#include "tracks.internal.hpp"

namespace {
using namespace SOUND;

auto stated(Whole kind, Whole opens, Whole closes) -> Whole {
  if (kind != KIND::NOTES) return closes - opens;
  const Vector<Tempo> &tempos = TRANSPORT::held().tempos;
  return SCORE::pulsed(closes, tempos) - SCORE::pulsed(opens, tempos);
}

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::DRAFT::landed(
  const GUI::SAC::LADDER::Rung &step,
  const GUI::SAC::STROKE::Gesture &gesture) {
  const Row seat = seated(gesture);
  if (!gesture.dragged || seat.track == NONE) return;
  const Run run = pulled(gesture, step.span, snapping());
  if (
    run.closes <= run.opens ||
    TIMELINE::crossed(seat.track, seat.lane, run.opens, run.closes, NONE))
    return;
  const Whole kind = TIMELINE::held().tracks[seat.track].lanes[seat.lane].kind;
  const Whole stock = INVENTORY::add(VIEWS::KINDS::fresh(kind), kind);
  if (stock == NONE) return;
  INVENTORY::length(stock, ::stated(kind, run.opens, run.closes));
  const SOUND::ARRANGEMENT::TRACK::LANE::Clip span = {
    .stock = stock,
    .at = run.opens,
    .from = 0,
    .frames = run.closes - run.opens};
  const Whole index =
    TIMELINE::place(INVENTORY::held(), seat.track, seat.lane, span);
  if (index == NONE) return;
  GUI::set(VIEWS::document(), VIEWS::TRACKS::ROWS, GUI::Cursor{seat.track});
  HISTORY::record(
    {.act = "clip",
     .placements = {
       {.track = seat.track,
        .lane = seat.lane,
        .placement = index,
        .span = span}}});
}
