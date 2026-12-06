// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <utility>

#include "../views.split.regions.hpp"
#include "arranger.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::SPLIT::BELOW;
using VIEWS::SPLIT::UPPER;

constexpr STRING::Hot GRIP = "arranger.handle";
constexpr STRING::Hot SHOWN = "shown";
constexpr STRING::Hot HIDDEN = "hidden";

struct Seat {
  GUI::Position written;
  Whole region = UPPER;
  Whole born = 0;
  Flag known = false;
  Flag stale = true;
  Flag shown = false;
};

struct Placed {
  GUI::Position each[VIEWS::ARRANGER::TOOLS::SEATS];
  Flag docks = false;
};
VIEWS::WINDOWS::Each<Placed> placed;
VIEWS::Sided<Seat> seats;

auto unknown() -> Flag {
  return std::ranges::none_of(::seats.here(), &Seat::known);
}

auto served() -> Whole { return VIEWS::beneath() ? BELOW : UPPER; }

void heard(GUI::Handle page, Whole seat) {
  if (!GUI::GET::moved(page, ::GRIP)) return;
  ::placed().each[seat] = GUI::GET::position(page, ::GRIP);
  ::seats().written = ::placed().each[seat];
}

void founded(GUI::Handle page) {
  const Whole regions = std::size(VIEWS::SPLIT::REGIONS);
  ::Placed &held = ::placed();
  if (::unknown())
    std::fill_n(held.each, regions, GUI::GET::position(page, ::GRIP));
  if (!std::exchange(held.docks, true))
    std::fill_n(
      held.each + regions, regions, VIEWS::ARRANGER::TOOLS::docked(page));
}

void said(SHELL::Session &session, const Seat &seat) {
  session.print(std::format(
    "palette {} {}", VIEWS::SPLIT::REGIONS[seat.region],
    seat.shown ? ::SHOWN : ::HIDDEN));
}

void lit(GUI::Handle page, Whole region) {
  ::Seat &seat = ::seats();
  const Flag on =
    !VIEWS::ARRANGER::doubled() || VIEWS::SPLIT::focused() == region;
  seat.region = region;
  if (!seat.stale && on == seat.shown) return;
  GUI::set(page, ::GRIP, GUI::Visibility{on});
  seat.shown = on;
}

}  // namespace

void SOUND::VIEWS::ARRANGER::TOOLS::seat(GUI::Handle page) {
  ::Seat &seat = ::seats();
  if (VIEWS::reborn(seat.born)) seat.stale = true;
  const Flag session = turned() == NONE;
  fit(page, session);
  ::founded(page);
  seat.known = true;
  const Whole region = ::served();
  const Whole place = seated(region, session);
  ::heard(page, place);
  ::lit(page, region);
  const GUI::Position wanted = roomed(page, region, ::placed().each[place]);
  ::placed().each[place].y = wanted.y;
  beside(page, session, wanted);
  if (!seat.stale && wanted == seat.written) return;
  GUI::set(page, ::GRIP, wanted);
  seat.written = wanted;
  seat.stale = false;
}

void SOUND::VIEWS::ARRANGER::TOOLS::state(SHELL::Session &session) {
  if (!doubled()) return ::said(session, ::seats());
  for (const ::Seat &seat : ::seats.here()) ::said(session, seat);
}

auto SOUND::VIEWS::ARRANGER::TOOLS::GET::places()
  -> std::span<const GUI::Position> {
  return ::placed().each;
}

void SOUND::VIEWS::ARRANGER::TOOLS::restore(
  std::span<const GUI::Position> kept, Flag docks) {
  std::ranges::copy(kept.first(std::size(::placed().each)), ::placed().each);
  ::placed().docks = docks;
  for (::Seat &seat : ::seats.each) seat.known = seat.stale = true;
}
