// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../graph.hpp"
#include "views.internal.hpp"
#include "views.split.hpp"
#include "views.split.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::SPLIT::BELOW;
using VIEWS::SPLIT::Seat;
using VIEWS::SPLIT::SHUT;
using VIEWS::SPLIT::UPPER;

struct Stood {
  Float height = SHUT, written = SHUT, last = SHUT;
  Flag known = false, wide = false;
  Whole born = 0;
};
VIEWS::WINDOWS::Each<Stood> stood;

void edged() {
  const Flag now = VIEWS::SPLIT::open();
  if (now != ::stood().wide) VIEWS::SPLIT::focus(now ? BELOW : UPPER);
  ::stood().wide = now;
}

void handled(GUI::Handle page, const Seat &seat) {
  const Float y = GUI::GET::position(page, VIEWS::SPLIT::BAR).y;
  if (::stood().known && y != ::stood().written)
    ::stood().height = std::clamp(seat.foot - y, ::SHUT, seat.room);
  if (!GUI::GET::moved(page, VIEWS::SPLIT::BAR)) return;
  if (VIEWS::SPLIT::open())
    ::stood().last = ::stood().height;
  else
    ::stood().height = ::SHUT;
  ::edged();
}

void toggled(GUI::Handle page) {
  const Flag bar = GUI::GET::activated(page, VIEWS::SPLIT::BAR);
  const Flag strip = GUI::GET::clicked(page, VIEWS::SPLIT::TOGGLE);
  if (bar || strip) VIEWS::SPLIT::toggle();
}

void seated(GUI::Handle page, const Seat &seat, Float tall) {
  const GUI::Position at = GUI::GET::position(page, VIEWS::SPLIT::BAR);
  ::stood().written = seat.foot - tall;
  ::stood().known = true;
  if (at.y != ::stood().written)
    GUI::set(page, VIEWS::SPLIT::BAR, GUI::Position{at.x, ::stood().written});
  const Flag on = VIEWS::SPLIT::open();
  if (GUI::GET::visibility(page, VIEWS::SPLIT::BAND) != on)
    GUI::set(page, VIEWS::SPLIT::BAND, GUI::Visibility{on});
}

}  // namespace

auto SOUND::VIEWS::SPLIT::height() -> Float { return ::stood().height; }

void SOUND::VIEWS::SPLIT::frame() {
  keyed();
  const GUI::Handle page = sheet();
  RELAY::watch(page);
  if (reborn(::stood().born)) ::stood().known = false;
  const Seat seat = measured(page);
  if (seat.depth <= ::SHUT || seat.bar <= ::SHUT) return;
  pressed(page);
  ::handled(page, seat);
  ::toggled(page);
  const Float tall = std::min(::stood().height, seat.room);
  ::seated(page, seat, tall);
  grounded(page, seat, tall);
  chose();
  rooted(page, seat, tall);
}

auto SOUND::VIEWS::SPLIT::last() -> Float { return ::stood().last; }

void SOUND::VIEWS::SPLIT::toggle() {
  const Seat seat = measured(sheet());
  const Float back =
    ::stood().last > ::SHUT ? ::stood().last : seat.depth * SHARE;
  ::stood().height = open() ? ::SHUT : std::min(back, seat.room);
  ::edged();
}

void SOUND::VIEWS::SPLIT::seat(Float tall) {
  ::stood().height = std::clamp(tall, ::SHUT, measured(sheet()).room);
  if (open()) ::stood().last = ::stood().height;
  ::edged();
}

void SOUND::VIEWS::SPLIT::restore(Float tall, Float kept) {
  ::stood().height = tall;
  ::stood().last = kept;
  ::stood().wide = open();
}
