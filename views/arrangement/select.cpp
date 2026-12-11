// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>
#include <island/gui/stroke.hpp>

#include "../../boards.hpp"
#include "lanes.internal.hpp"
#include "select.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::ARRANGEMENT::Box;
namespace MARQUEE = VIEWS::ARRANGEMENT::MARQUEE;

constexpr STRING::Hot DOOR = "arrangement.select";
constexpr STRING::Hot PENCIL = "arrangement.draw";
constexpr STRING::Hot BAND = "arrangement.board.marquee";
constexpr STRING::Hot RINGED = "ring";
constexpr STRING::Hot MARKED = "selected";
constexpr STRING::Hot PLAIN = "icon";
constexpr Float HELD = 2.0f;
constexpr Flag RESTING = true;

VIEWS::WINDOWS::Each<Flag> selecting{::RESTING};
VIEWS::Sided<Flag> stood;
VIEWS::Sided<Whole> born;

void tools() {
  if (!VIEWS::TOOLS::serves()) return;
  const GUI::Handle page = VIEWS::TOOLS::page();
  if (GUI::GET::clicked(page, ::PENCIL)) ::selecting() = false;
  if (GUI::GET::clicked(page, ::DOOR)) ::selecting() = true;
  GUI::set(page, ::DOOR, GUI::Style{::selecting() ? ::MARKED : ::PLAIN});
  GUI::set(page, ::PENCIL, GUI::Style{::selecting() ? ::PLAIN : ::MARKED});
}

void shown(GUI::Handle page, const GUI::SAC::STROKE::Gesture &gesture) {
  const Flag showing = gesture.standing && gesture.dragged;
  GUI::set(page, ::BAND, GUI::Visibility{showing});
  if (!showing) return;
  const MARQUEE::Reach band = MARQUEE::reached(gesture);
  GUI::set(page, ::BAND, GUI::Position{band.west, band.north});
  GUI::set(
    page, ::BAND, GUI::Extent{band.east - band.west, band.south - band.north});
}

void closed(GUI::Handle page, const GUI::SAC::STROKE::Gesture &gesture) {
  const MARQUEE::Reach band = MARQUEE::reached(gesture);
  const Vector<Box> &laid = VIEWS::ARRANGEMENT::boxes();
  const String board = VIEWS::ARRANGEMENT::board();
  for (Whole row = 0; row < laid.size(); ++row)
    GUI::NGA::set(
      page, GUI::SAC::SEAT::named(board.c_str(), row).c_str(),
      GUI::NGA::Selected{
        gesture.dragged && !VIEWS::ARRANGEMENT::shut(laid[row].band) &&
        MARQUEE::caught(band, laid[row])});
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::drawing(
  const GUI::SAC::STROKE::Gesture &gesture) -> Flag {
  return ::selecting() == gesture.control;
}

void SOUND::VIEWS::ARRANGEMENT::drawn(Flag pencil) { ::selecting() = !pencil; }

auto SOUND::VIEWS::ARRANGEMENT::drawn() -> Flag { return !::selecting(); }

void SOUND::VIEWS::ARRANGEMENT::easel() { ::tools(); }

void SOUND::VIEWS::ARRANGEMENT::easel(SHELL::Session &session) {
  if (!::selecting()) session.print("easel draw");
  const Vector<Whole> rows = chosen();
  if (rows.empty()) return;
  String said;
  for (const Whole row : rows) said += std::format(" {}", row);
  session.print(std::format("chosen {}{}", rows.size(), said));
}

void SOUND::VIEWS::ARRANGEMENT::marquee() {
  const GUI::Handle page = VIEWS::document();
  if (VIEWS::reborn(::born())) ::stood() = false;
  if (!::stood()) {
    BOARDS::place(page, board().c_str(), "panel", String(::BAND), {}, {});
    GUI::set(page, ::BAND, GUI::Style{::RINGED});
    GUI::set(page, ::BAND, GUI::Depth{::HELD});
    ::stood() = true;
  }
  const GUI::SAC::STROKE::Gesture gesture = VIEWS::ARRANGEMENT::stroke();
  const Flag picking = !drawing(gesture) && MARQUEE::grounded(gesture);
  ::shown(
    page, gesture.standing && picking ? gesture : GUI::SAC::STROKE::Gesture{});
  if (gesture.closed && picking) ::closed(page, gesture);
}
