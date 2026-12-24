// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../history.hpp"
#include "piano.acts.hpp"
#include "piano.handed.hpp"
#include "piano.hands.hpp"
#include "piano.internal.hpp"
#include "piano.touch.hpp"

namespace {
using namespace SOUND;
namespace HANDS = SOUND::VIEWS::ROLL::HANDS;

Flag pulling = false;

void pulled(GUI::Handle page, Flag free) {
  const Vector<VIEWS::ROLL::Pip> &drawn = VIEWS::ROLL::plates();
  Flag moving = false;
  for (const Whole row : free ? HANDS::handed() : Vector<Whole>{}) {
    if (row >= drawn.size() || drawn[row].index == NONE) continue;
    if (!GUI::GET::moved(page, HANDS::handle(row).c_str())) continue;
    if (!::pulling) {
      HISTORY::begin();
      ::pulling = true;
    }
    moving = true;
    HANDS::pull(page, row, drawn[row]);
  }
  if (!moving && ::pulling) {
    HISTORY::end();
    ::pulling = false;
  }
}

}  // namespace

void SOUND::VIEWS::ROLL::hands() {
  const GUI::Handle page = document();
  const Flag rested = ROLL::MODE::held() != ROLL::MODE::SELECT;
  HANDS::sense(page);
  ::pulled(page, !rested);
  if (rested) return HANDS::grip(page, plates());
  grasped(page);
  HANDS::drop(page);
  HANDS::grab(page);
  HANDS::spanned(page);
  HANDS::erased(page);
  HANDS::grip(page, plates());
}
