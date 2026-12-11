// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/carry.hpp>
#include <island/gui/stroke.hpp>

#include "piano.acts.hpp"
#include "piano.easel.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot MODE = "draw";
constexpr STRING::Hot DRAW = "piano.draw";
constexpr STRING::Hot PICK = "piano.pick";
constexpr STRING::Hot MARKED = "selected";
constexpr STRING::Hot PLAIN = "icon";

auto cell() -> Float {
  const SOUND::VIEWS::ROLL::SYSTEMS::Piece piece =
    SOUND::VIEWS::ROLL::SYSTEMS::cut(0, SOUND::VIEWS::ROLL::grained()).front();
  return piece.to - piece.from;
}

}  // namespace

void SOUND::VIEWS::ROLL::EASEL::stand(GUI::Handle page) {
  const String board = VIEWS::ROLL::board();
  const Flag pencil = VIEWS::ROLL::drawn();
  VIEWS::draw(
    pencil
      ? GUI::SAC::STROKE::
          Mode{board.c_str(), ::MODE, {::cell(), VIEWS::ROLL::STEP}, GUI::SAC::STROKE::Mode::BOARD}
      : GUI::SAC::STROKE::Mode{});
  GUI::SAC::CARRY::watch(
    page, pencil ? GUI::SAC::CARRY::Watch{} : VIEWS::ROLL::watched());
}

void SOUND::VIEWS::ROLL::EASEL::doors() {
  if (!VIEWS::TOOLS::serves()) return;
  const GUI::Handle page = VIEWS::TOOLS::page();
  if (GUI::GET::clicked(page, ::DRAW)) VIEWS::ROLL::drawn(true);
  if (GUI::GET::clicked(page, ::PICK)) VIEWS::ROLL::drawn(false);
  const Flag pencil = VIEWS::ROLL::drawn();
  GUI::set(page, ::DRAW, GUI::Style{pencil ? ::MARKED : ::PLAIN});
  GUI::set(page, ::PICK, GUI::Style{pencil ? ::PLAIN : ::MARKED});
}
