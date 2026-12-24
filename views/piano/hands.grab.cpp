// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>

#include <island/gui/carry.hpp>
#include <island/gui/seat.hpp>

#include "../../inventory.hpp"
#include "piano.acts.hpp"
#include "piano.hands.hpp"
#include "piano.internal.hpp"
#include "piano.loose.hpp"

namespace {
using namespace SOUND;
namespace HANDS = SOUND::VIEWS::ROLL::HANDS;

VIEWS::Sided<HANDS::Hold> holding;

auto crossing(const VIEWS::ROLL::Pip &pip) -> Integer {
  const Score &opened = INVENTORY::held().stocks[pip.stock].score;
  if (pip.index >= opened.notes.size()) return 0;
  return Integer(opened.notes[pip.index].at) - Integer(pip.at);
}

auto noted(const VIEWS::ROLL::Pip &pip) -> Flag {
  if (pip.stock >= INVENTORY::held().stocks.size()) return false;
  return pip.index < INVENTORY::held().stocks[pip.stock].score.notes.size();
}

}  // namespace

void SOUND::VIEWS::ROLL::HANDS::grab(GUI::Handle page) {
  const STRING::Cold box = GUI::SAC::CARRY::GET::carried(page);
  if (box.empty()) return release();
  if (::holding().row != NONE) return;
  const Whole row = GUI::SAC::SEAT::row(String(box), board().c_str());
  const Vector<Pip> &drawn = plates();
  if (row >= drawn.size()) return;
  const Pip &pip = drawn[row];
  if (pip.index == NONE) return;
  if (pip.stock == NONE) {
    if (pip.index < loose().size()) ::holding() = {row, pip, 0};
    return;
  }
  if (::noted(pip)) ::holding() = {row, pip, ::crossing(pip)};
}

void SOUND::VIEWS::ROLL::HANDS::release() { ::holding() = {}; }

auto SOUND::VIEWS::ROLL::HANDS::GET::hold() -> const Hold & {
  return ::holding();
}

auto SOUND::VIEWS::ROLL::HANDS::held() -> Pip {
  return ::holding().row == NONE ? Pip{} : ::holding().pip;
}

void SOUND::VIEWS::ROLL::HANDS::lift(Vector<Pip> &wanted) {
  const Hold &hold = ::holding();
  if (hold.row == NONE) return;
  for (auto slot = wanted.begin(); slot != wanted.end(); ++slot)
    if (
      slot->stock == hold.pip.stock && slot->index == hold.pip.index &&
      slot->at == hold.pip.at) {
      wanted.erase(slot);
      break;
    }
  Pip ghost = hold.pip;
  ghost.index = NONE;
  const Whole row = std::min<Whole>(hold.row, wanted.size());
  wanted.insert(std::next(wanted.begin(), Integer(row)), ghost);
}
