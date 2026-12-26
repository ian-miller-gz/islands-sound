// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include <island/gui/stroke.hpp>

#include "../../history.hpp"
#include "../../inventory.hpp"
#include "../../timeline.hpp"
#include "wave.held.hpp"
#include "wave.internal.hpp"

namespace {
using namespace SOUND;
namespace WAVE = SOUND::VIEWS::WAVE;
namespace LANE = SOUND::VIEWS::LANE;

auto slipped(const WAVE::Clip &clip, Float travel) -> Whole {
  const Inventory &pool = INVENTORY::held();
  if (clip.stock >= pool.stocks.size()) return clip.from;
  const Stock &stock = pool.stocks[clip.stock];
  const Integer length = Integer(INVENTORY::length(stock));
  if (length == 0) return clip.from;
  const Integer at =
    Integer(clip.from) - Integer(std::lround(travel / clip.ratio));
  if (stock.take.rough) return Whole(std::max<Integer>(at, 0));
  return Whole((at % length + length) % length);
}

auto slip(
  const Vector<WAVE::Clip> &seated, const GUI::SAC::STROKE::Gesture &gesture)
  -> WAVE::Held {
  const Whole row = WAVE::under(seated, gesture.from.at.x);
  if (row == NONE) return {};
  const WAVE::Clip &was = seated[row];
  WAVE::Clip now = was;
  if (gesture.dragged) now.from = ::slipped(was, WAVE::travelled(gesture));
  return {WAVE::SLIP, row, was, now, now.from != was.from};
}

auto aimed(const GUI::SAC::STROKE::Gesture &gesture) -> WAVE::Held {
  if (!gesture.standing && !gesture.closed) return {};
  const Vector<WAVE::Clip> seated = WAVE::placed();
  for (const auto hand : {WAVE::stretch, WAVE::fade, ::slip}) {
    const WAVE::Held held = hand(seated, gesture);
    if (held.row == NONE) continue;
    return LANE::GET::admitted(seated[held.row].at) ? held : WAVE::Held{};
  }
  return {};
}

}  // namespace

void SOUND::VIEWS::WAVE::retouch(
  Whole row, const Clip &was, const Clip &now, STRING::Hot act) {
  const LANE::Mark mark = laned();
  if (mark.lane == NONE) return;
  if (!TIMELINE::span(mark.track, mark.lane, row, now)) return;
  HISTORY::record(
    {.act = act,
     .verb = Edit::CHANGED,
     .placements = {
       {.track = mark.track,
        .lane = mark.lane,
        .placement = row,
        .span = now,
        .was = was}}});
}

void SOUND::VIEWS::WAVE::hands() {
  const String id = board();
  const Float scale = scaled();
  if (scale <= ORIGIN) return;
  VIEWS::draw(
    {id.c_str(),
     SLIP,
     {COLUMN / scale, deep()},
     GUI::SAC::STROKE::Mode::BOARD});
  const GUI::SAC::STROKE::Gesture gesture = stroke();
  choose(gesture);
  const Held now = ::aimed(gesture);
  hold(gesture.closed ? Held{} : now);
  if (gesture.closed && now.changed)
    retouch(now.row, now.was, now.now, now.act);
}
