// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>
#include <island/gui/stroke.hpp>

#include "../../timeline.hpp"
#include "../lane/lane.mark.hpp"
#include "choice.internal.hpp"
#include "grips.internal.hpp"
#include "lanes.internal.hpp"
#include "stroke.internal.hpp"
#include "tracks.internal.hpp"

namespace {
using namespace SOUND;
namespace ARRANGEMENT = SOUND::VIEWS::ARRANGEMENT;

auto chose(const GUI::SAC::STROKE::Gesture &gesture) -> Whole {
  if (!gesture.closed || gesture.dragged) return NONE;
  if (ARRANGEMENT::doored(GUI::GET::hover(VIEWS::document()))) return NONE;
  const Whole track = ARRANGEMENT::ribboned(gesture.from.at.y);
  return track < TIMELINE::held().tracks.size() ? track : NONE;
}

auto laned(const GUI::SAC::STROKE::Gesture &gesture) -> Flag {
  const GUI::Position at = gesture.from.at;
  if (ARRANGEMENT::shelved(at.y) || ARRANGEMENT::boxed(at.x, at.y) != NONE)
    return false;
  return ARRANGEMENT::gutter(at.x) || !ARRANGEMENT::gripped(gesture);
}

void marked(const GUI::SAC::STROKE::Gesture &gesture) {
  if (!::laned(gesture)) return;
  const ARRANGEMENT::Row seat = ARRANGEMENT::row(gesture.from.at.y);
  const Vector<SOUND::ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (
    seat.track >= tracks.size() || seat.lane >= tracks[seat.track].lanes.size())
    return;
  if (gesture.shift) return VIEWS::LANE::join(seat.track, seat.lane);
  VIEWS::LANE::mark(seat.track, seat.lane);
  VIEWS::LANE::unscope(VIEWS::LANE::marked());
  VIEWS::ATTENTION::viewed().clip = NONE;
  ARRANGEMENT::chosen({});
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::ribboned(Float down) -> Whole {
  const Vector<Ribbon> runs = ribbons();
  for (Whole track = 0; track < runs.size(); ++track)
    if (runs[track].top <= down && down < runs[track].bottom) return track;
  return NONE;
}

void SOUND::VIEWS::ARRANGEMENT::choose() {
  const GUI::Handle page = VIEWS::document();
  const GUI::SAC::STROKE::Gesture gesture = VIEWS::ARRANGEMENT::stroke();
  second(gesture);
  const Whole track = ::chose(gesture);
  if (track == NONE) return;
  if (!gesture.shift) GUI::set(page, VIEWS::TRACKS::ROWS, GUI::Cursor{track});
  ::marked(gesture);
}
