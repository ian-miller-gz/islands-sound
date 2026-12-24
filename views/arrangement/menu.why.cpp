// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.menu.acts.hpp"
#include "../views.why.hpp"
#include "arrangement.opened.hpp"
#include "boxes.internal.hpp"
#include "tracks.internal.hpp"

namespace {
using namespace SOUND;

void track(Whole row) { VIEWS::WHY::raise({.track = row}); }

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::BOX::audible(Whole row) -> Flag {
  const Box &box = boxes()[row];
  return WHY::offered(box.track, box.lane);
}

void SOUND::VIEWS::ARRANGEMENT::BOX::why(Whole row) {
  const Box &box = boxes()[row];
  WHY::raise(
    {.track = box.track, .lane = box.lane, .placement = box.placement});
}

void SOUND::VIEWS::TRACKS::menu(GUI::Handle page) {
  static const Vector<MENU::Act> acts = {{.word = WHY::ROW, .act = ::track}};
  MENU::offer(page, ROWS, acts);
}
