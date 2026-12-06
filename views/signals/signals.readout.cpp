// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>

#include "signals.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot READOUT = "signals.readout";
constexpr STRING::Hot VALUE = "signals.readout.value";
constexpr STRING::Hot SAID = "readout {}";
constexpr Float AIR = 6.0f;

VIEWS::Sided<String> said;

auto faced(GUI::Handle page, GUI::Position at) -> GUI::Position {
  const GUI::NGA::Pan pan =
    GUI::NGA::GET::pan(page, VIEWS::SIGNALS::board().c_str());
  return {
    (at.x - pan.x) * VIEWS::SIGNALS::scaled() +
      VIEWS::SIGNALS::PLATE * VIEWS::SIGNALS::HALF,
    (at.y - pan.y) * VIEWS::SIGNALS::sunk() +
      VIEWS::SIGNALS::PLATE * VIEWS::SIGNALS::HALF};
}

auto kept(Float at, Float span, Float size) -> Float {
  return std::clamp(at, 0.0f, std::max(0.0f, span - size));
}

auto seated(GUI::Handle page, GUI::Position point) -> GUI::Position {
  const String board = VIEWS::SIGNALS::board();
  const GUI::Extent field = GUI::GET::measured(page, board.c_str());
  const GUI::Room room = GUI::GET::room(page, board.c_str());
  const GUI::Extent size = GUI::GET::extent(page, ::READOUT);
  const Float reach = VIEWS::SIGNALS::PLATE * VIEWS::SIGNALS::HALF + ::AIR;
  Float x = point.x + reach;
  if (x + size.w > field.w) x = point.x - reach - size.w;
  return {
    room.west + ::kept(x, field.w, size.w),
    room.north +
      ::kept(point.y - size.h * VIEWS::SIGNALS::HALF, field.h, size.h)};
}

void hidden(GUI::Handle page) {
  ::said().clear();
  GUI::set(page, ::READOUT, GUI::Visibility{false});
}

}  // namespace

void SOUND::VIEWS::SIGNALS::readout() {
  const GUI::Handle page = document();
  const String held = GUI::SAC::CARRY::GET::carried(page);
  const Whole row = GUI::SAC::SEAT::row(held, board().c_str());
  if (held.empty() || row >= shown().size()) return ::hidden(page);
  const GUI::Position at = GUI::GET::position(page, held.c_str());
  ::said() = spoken(up(at.y)) + unit();
  GUI::set(page, ::VALUE, GUI::Text{::said()});
  GUI::set(page, ::READOUT, ::seated(page, ::faced(page, at)));
  GUI::set(page, ::READOUT, GUI::Visibility{true});
}

void SOUND::VIEWS::SIGNALS::readout(SHELL::Session &session) {
  if (!::said().empty()) session.print(std::format(::SAID, ::said()));
}
