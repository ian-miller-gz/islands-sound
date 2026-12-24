// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.cycle.hpp"
#include "views.flags.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot BOUND = "endflag", FAINT = "endflagfaint";
constexpr STRING::Hot RULER = "ruler";
constexpr STRING::Hot BOTH[] = {VIEWS::OPENED, VIEWS::CLOSED};
constexpr Flag BARE = false;

}  // namespace

void SOUND::VIEWS::FLAGS::bounded(const Seat &seat) {
  for (STRING::Hot end : ::BOTH)
    VIEWS::hoist(
      seat.strip, named(seat.strip, VIEWS::ENDS, end),
      seat.still ? ::FAINT : ::BOUND, ::BARE, named(::RULER, VIEWS::ENDS, end),
      seat.still);
}

void SOUND::VIEWS::FLAGS::stilled(Seat &seat, Flag still) {
  if (seat.still == still) return;
  loops(seat, 0);
  tags(seat, 0);
  for (STRING::Hot end : ::BOTH)
    VIEWS::strike(named(seat.strip, VIEWS::ENDS, end), ::BARE);
  seat.still = still;
  bounded(seat);
}
