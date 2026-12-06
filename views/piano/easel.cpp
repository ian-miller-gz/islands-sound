// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include <island/gui/carry.hpp>
#include <island/gui/nga.hpp>
#include <island/gui/stroke.hpp>

#include "piano.acts.hpp"
#include "piano.easel.hpp"
#include "piano.internal.hpp"
#include "piano.paper.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot MODE = "draw";
constexpr STRING::Hot DRAW = "piano.draw";
constexpr STRING::Hot PICK = "piano.pick";
constexpr STRING::Hot MARKED = "selected";
constexpr STRING::Hot PLAIN = "icon";
constexpr Float STILL = 0.0f;

Flag drawing = false;
Flag stroking = false;

void stroked(Flag standing) {
  if (standing == ::stroking) return;
  ::stroking = standing;
  if (standing)
    HISTORY::begin();
  else
    HISTORY::end();
}

auto railed() -> Float {
  const Float scale = VIEWS::ROLL::scaled();
  const Float margin = VIEWS::ROLL::margin();
  return scale > ::STILL ? margin / scale : margin;
}

void stated(GUI::Handle page) {
  const String board = VIEWS::ROLL::board();
  VIEWS::draw(
    ::drawing
      ? GUI::SAC::STROKE::
          Mode{board.c_str(), ::MODE, {VIEWS::ROLL::across(VIEWS::ROLL::grained()), VIEWS::ROLL::STEP}, GUI::SAC::STROKE::Mode::BOARD}
      : GUI::SAC::STROKE::Mode{});
  GUI::SAC::CARRY::watch(
    page, ::drawing ? GUI::SAC::CARRY::Watch{} : VIEWS::ROLL::watched());
}

void tools(GUI::Handle page) {
  if (GUI::GET::clicked(page, ::DRAW)) VIEWS::ROLL::drawn(true);
  if (GUI::GET::clicked(page, ::PICK)) VIEWS::ROLL::drawn(false);
  const Flag pencil = VIEWS::ROLL::drawn();
  GUI::set(page, ::DRAW, GUI::Style{pencil ? ::MARKED : ::PLAIN});
  GUI::set(page, ::PICK, GUI::Style{pencil ? ::PLAIN : ::MARKED});
}

}  // namespace

auto SOUND::VIEWS::ROLL::EASEL::fielded(GUI::Handle page, Float x) -> Flag {
  const Float west =
    GUI::NGA::GET::pan(page, VIEWS::ROLL::board().c_str()).x + ::railed();
  return x >= west;
}

void SOUND::VIEWS::ROLL::easel() {
  const GUI::Handle page = document();
  ::tools(page);
  ::stated(page);
  EASEL::ghost(page, ::drawing);
  if (!::drawing) return ::stroked(false);
  const GUI::SAC::STROKE::Gesture gesture = VIEWS::GET::gesture();
  if (!gesture.standing && !gesture.closed) return ::stroked(false);
  if (EASEL::yielded(page, gesture)) return ::stroked(false);
  if (!EASEL::fielded(page, gesture.from.at.x)) return ::stroked(false);
  if (gesture.opened) {
    ::stroked(true);
    begun(page, gesture.from.cell);
  }
  const Flag rubbed =
    gesture.closed && ended(page, gesture.to.cell, gesture.dragged);
  if (!rubbed) painted(page, GUI::SAC::STROKE::GET::laid(page));
  if (gesture.closed) ::stroked(false);
}

void SOUND::VIEWS::ROLL::drawn(Flag pencil) {
  if (pencil && !::drawing) dropped(document());
  ::drawing = pencil;
}

auto SOUND::VIEWS::ROLL::drawn() -> Flag { return ::drawing; }

void SOUND::VIEWS::ROLL::easel(SHELL::Session &session) {
  const STRING::Cold mode = GUI::SAC::STROKE::GET::mode(document());
  session.print(std::format(
    "easel mode {}", mode.empty() ? String("select") : String(mode)));
  if (::drawing) EASEL::ghost(session);
}
