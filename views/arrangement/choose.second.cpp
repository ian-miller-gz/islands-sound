// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>
#include <island/gui/stroke.hpp>

#include "arrangement.internal.hpp"
#include "choice.internal.hpp"

namespace {
using namespace SOUND;
namespace ARRANGEMENT = SOUND::VIEWS::ARRANGEMENT;
using GUI::SAC::STROKE::Gesture;

struct Press {
  Whole row = NONE;
  Flag active = false;
};

VIEWS::Sided<Vector<Whole>> chosen;
VIEWS::Sided<Press> press;

auto opened(const Gesture &gesture) -> Whole {
  const Whole row = ARRANGEMENT::boxed(gesture.from.at.x, gesture.from.at.y);
  return ::chosen() == Vector<Whole>{row} ? row : NONE;
}

auto activated(GUI::Handle page, const String &board) -> Flag {
  return std::ranges::any_of(GUI::GET::events(page), [&](const auto &event) {
    return event.kind == GUI::Event::ACTIVATED && event.id == board;
  });
}

void closed(GUI::Handle page, const Gesture &gesture) {
  const Press was = std::exchange(::press(), {});
  if (gesture.dragged || was.active || was.row >= ARRANGEMENT::boxes().size())
    return;
  const String board = ARRANGEMENT::board();
  GUI::NGA::set(
    page, GUI::SAC::SEAT::named(board.c_str(), was.row).c_str(),
    GUI::NGA::Selected{false});
}

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::second(const Gesture &gesture) {
  const GUI::Handle page = VIEWS::document();
  if (gesture.opened) ::press() = {::opened(gesture), false};
  if (::activated(page, board())) ::press().active = true;
  if (gesture.closed) ::closed(page, gesture);
  ::chosen() = ARRANGEMENT::chosen();
}
