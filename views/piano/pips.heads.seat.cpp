// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/nga.hpp>

#include "piano.modes.hpp"
#include "piano.pips.hpp"
#include "piano.staff.hpp"

namespace {
using namespace SOUND;
namespace HEADS = SOUND::VIEWS::ROLL::HEADS;

VIEWS::Sided<Vector<HEADS::Worn>> worn;
VIEWS::Sided<Whole> born;

auto inked(const VIEWS::ROLL::Pip &pip, const Vector<Whole> &chosen, Whole row)
  -> Whole {
  if (pip.stock == NONE) return HEADS::AFLOAT;
  return std::ranges::binary_search(chosen, row) ? HEADS::CHOSEN
                                                 : HEADS::RESTING;
}

auto facts(
  const VIEWS::ROLL::Pip &pip, const Vector<Whole> &chosen, Whole row,
  Whole notation) -> HEADS::Worn {
  if (!VIEWS::ROLL::GET::staffed())
    return {NONE, NONE, notation, NONE, NONE, VIEWS::ROLL::STAFF::NOWHERE};
  return {pip.pitch,          ::inked(pip, chosen, row),
          notation,           VIEWS::ROLL::tier(pip),
          HEADS::banded(pip), VIEWS::ROLL::STAFF::placed(pip.pitch)};
}

}  // namespace

void SOUND::VIEWS::ROLL::HEADS::seat(
  GUI::Handle page, const Vector<Pip> &wanted, const Vector<Whole> &rows) {
  if (VIEWS::reborn(::born())) ::worn().clear();
  const Whole notation = GET::notation();
  if (!GET::staffed() && ::worn().empty()) return;
  if (::worn().size() > wanted.size()) ::worn().resize(wanted.size());
  for (; ::worn().size() < wanted.size(); ::worn().push_back({}))
    stand(page, ::worn().size());
  const Vector<Whole> held = chosen(page);
  for (const Whole row : rows) {
    const Worn now = ::facts(wanted[row], held, row, notation);
    if (now == ::worn()[row]) continue;
    dress(page, row, now);
    ::worn()[row] = now;
  }
}

void SOUND::VIEWS::ROLL::SHED::heads() {
  const GUI::Handle page = document();
  if (VIEWS::reborn(::born())) ::worn().clear();
  for (Whole row = 0; row < ::worn().size(); ++row) HEADS::drop(page, row);
  ::worn().clear();
}
