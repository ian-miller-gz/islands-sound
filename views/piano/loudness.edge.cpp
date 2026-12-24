// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "piano.loudness.hpp"
#include "piano.notation.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace LOUDNESS = SOUND::VIEWS::ROLL::LOUDNESS;

constexpr STRING::Hot PANEL = "piano";
constexpr STRING::Hot EDGE = "piano.loudness.edge";
constexpr STRING::Hot HANDLE = "piano.loudness.edge.handle";
constexpr STRING::Hot DRESS[] = {"handle", "handlelit"};
const CONSTANTS::Constant ROOM{
  "piano.velocity.room", "Room over velocities", 96.0f, 24.0f, 400.0f};
constexpr Float UNREAD = 0.0f;

struct Seat {
  Float resting = ::UNREAD, written = 0.0f, anchor = 0.0f, base = 0.0f;
  Flag known = false, carried = false, shown = false, lit = false;
};

VIEWS::Sided<Seat> seats;
VIEWS::Sided<Whole> born;

auto most(GUI::Handle page, Float least) -> Float {
  const String board = ROLL::board();
  const Float full = GUI::GET::measured(page, ::PANEL).h -
                     GUI::GET::position(page, board.c_str()).y;
  return std::max(least, full - ::ROOM);
}

void pulled(GUI::Handle page, Seat &seat) {
  const Float y = GUI::GET::position(page, ::EDGE).y;
  if (seat.known && !seat.carried && y != seat.written) {
    seat.carried = true;
    seat.anchor = seat.written;
    seat.base = LOUDNESS::tall(page);
  }
  if (seat.carried)
    ROLL::faced().deep = std::clamp(
      seat.base + seat.anchor - y, seat.resting, ::most(page, seat.resting));
  if (GUI::GET::moved(page, ::EDGE)) seat.carried = false;
}

void seated(GUI::Handle page, Seat &seat) {
  const GUI::Position at = GUI::GET::position(page, ::EDGE);
  seat.written =
    GUI::GET::origin(page, ::EDGE).y - GUI::GET::origin(page, ::PANEL).y;
  seat.known = true;
  if (at.y != seat.written)
    GUI::set(page, ::EDGE, GUI::Position{at.x, seat.written});
  const Float run = GUI::GET::measured(page, ROLL::board().c_str()).w;
  const GUI::Extent size = GUI::GET::extent(page, ::EDGE);
  if (run > 0.0f && size.w != run)
    GUI::set(page, ::EDGE, GUI::Extent{run, size.h});
}

void dressed(GUI::Handle page, Seat &seat) {
  const String hover(GUI::GET::hover(page));
  const Flag lit = seat.carried || hover == ::EDGE || hover == ::HANDLE;
  if (lit == seat.lit) return;
  GUI::set(page, ::HANDLE, GUI::Style{::DRESS[Whole(lit)]});
  seat.lit = lit;
}

}  // namespace

auto SOUND::VIEWS::ROLL::LOUDNESS::tall(GUI::Handle page) -> Float {
  Seat &seat = ::seats();
  if (VIEWS::reborn(::born())) seat = {};
  if (seat.resting == ::UNREAD) seat.resting = GUI::GET::extent(page, STRIP).h;
  const Float kept = ROLL::seen().deep;
  if (kept < seat.resting) return seat.resting;
  return std::min(kept, ::most(page, seat.resting));
}

void SOUND::VIEWS::ROLL::LOUDNESS::edge(GUI::Handle page, Flag open) {
  tall(page);
  Seat &seat = ::seats();
  if (seat.shown != open) GUI::set(page, ::EDGE, GUI::Visibility{open});
  seat.shown = open;
  if (!open) return;
  ::pulled(page, seat);
  if (!seat.carried) ::seated(page, seat);
  ::dressed(page, seat);
}
