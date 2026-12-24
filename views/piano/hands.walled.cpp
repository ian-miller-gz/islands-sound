// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/seat.hpp>

#include "../../text.hpp"
#include "piano.hands.hpp"
#include "piano.internal.hpp"
#include "piano.notice.hpp"
#include "piano.spans.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;

auto spanned(const ROLL::Pip &pip) -> ROLL::Span {
  for (const ROLL::Span &span : ROLL::spans())
    if (span.stock == pip.stock && pip.at >= span.opens && pip.at < span.closes)
      return span;
  return {};
}

}  // namespace

auto SOUND::VIEWS::ROLL::HANDS::walled(const Vector<Pip> &pips, Integer by)
  -> Integer {
  for (const Pip &pip : pips) {
    const Span span = ::spanned(pip);
    if (span.stock == NONE) continue;
    const Integer west = Integer(span.opens) - Integer(pip.at);
    const Integer east = Integer(span.turns) - Integer(pip.at + pip.length);
    by = std::clamp(by, west, std::max<Integer>(east, 0));
  }
  return by;
}

auto SOUND::VIEWS::ROLL::HANDS::bounded(const Pip &pip, Whole length) -> Whole {
  const Span span = ::spanned(pip);
  if (span.stock == NONE || pip.at >= span.turns) return length;
  return std::min(length, span.turns - pip.at);
}

void SOUND::VIEWS::ROLL::HANDS::fenced(
  const Pip &leader, const Vector<Pip> &mates, GUI::Walls &walls) {
  const Span span = ::spanned(leader);
  if (span.stock == NONE) return;
  for (const Pip &mate : mates)
    if (mate.stock != NONE && ::spanned(mate).opens != span.opens) return;
  const Integer reach = Integer(span.closes - span.opens);
  const SYSTEMS::Place west =
    SYSTEMS::placed(Whole(Integer(leader.at) + walled({leader}, -reach)));
  const SYSTEMS::Place east =
    SYSTEMS::placed(Whole(Integer(leader.at) + walled({leader}, reach)));
  if (west.system != east.system) return;
  walls.west = west.x;
  walls.east = east.x;
}

auto SOUND::VIEWS::ROLL::HANDS::carried(const Hold &hold, Whole row, Pip &pip)
  -> Flag {
  const Vector<Pip> &drawn = plates();
  if (row != hold.row && row >= drawn.size()) return false;
  pip = row == hold.row ? hold.pip : drawn[row];
  return pip.index != NONE;
}

auto SOUND::VIEWS::ROLL::HANDS::shift(
  const Vector<GUI::SAC::CARRY::Drop> &landings, const Hold &hold,
  const GUI::SAC::CARRY::Drop &hand) -> Shift {
  Shift taken = shifted(hold.row, hold.pip, hand);
  Vector<Pip> seated;
  for (const GUI::SAC::CARRY::Drop &landing : landings) {
    Pip pip;
    const Whole row = GUI::SAC::SEAT::row(String(landing.id), board().c_str());
    if (carried(hold, row, pip) && pip.stock != NONE) seated.push_back(pip);
  }
  if (seated.empty()) return taken;
  const Integer kept = walled(seated, taken.at);
  said(kept == taken.at ? String() : TEXT::get(WALLED));
  taken.at = kept;
  return taken;
}
