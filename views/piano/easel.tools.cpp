// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/carry.hpp>
#include <island/gui/stroke.hpp>

#include "piano.bench.hpp"
#include "piano.easel.hpp"
#include "piano.touch.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot MODE = "draw";
constexpr STRING::Hot MARKED = "selected";
constexpr STRING::Hot PLAIN = "icon";

struct Door {
  STRING::Hot id = "";
  Whole mode = 0;
};

constexpr Door DOORS[] = {
  {"piano.draw", SOUND::VIEWS::ROLL::MODE::DRAW},
  {"piano.pick", SOUND::VIEWS::ROLL::MODE::SELECT},
  {"piano.edit", SOUND::VIEWS::ROLL::MODE::EDIT}};

constexpr STRING::Hot NOTES[] = {
  "piano.bench.length.label", "piano.bench.length", "piano.rule.values",
  "piano.bench.loud",         "piano.invert",       "piano.reverse",
  "piano.loudness.door",      "piano.rule.tools"};

constexpr STRING::Hot SONG[] = {"piano.bench.tonic", "piano.bench.scale"};

constexpr STRING::Hot CHANGES[] = {
  "piano.change.key", "piano.change.tempo", "piano.change.metre"};

constexpr Float FULL = 1.0f;

auto unzoomed() -> Float {
  return ::FULL / std::max(SOUND::VIEWS::ROLL::scaled(), ::FULL);
}

auto cell() -> Float {
  if (SOUND::VIEWS::ROLL::papered()) return SOUND::VIEWS::ROLL::EASEL::narrow();
  const SOUND::VIEWS::ROLL::SYSTEMS::Piece piece =
    SOUND::VIEWS::ROLL::SYSTEMS::cut(0, SOUND::VIEWS::ROLL::grained()).front();
  return piece.to - piece.from;
}

}  // namespace

auto SOUND::VIEWS::ROLL::EASEL::narrow() -> Float {
  return NARROW * ::unzoomed();
}

auto SOUND::VIEWS::ROLL::EASEL::shallow() -> Float {
  return papered() ? SHALLOW * ::unzoomed() : STEP;
}

void SOUND::VIEWS::ROLL::EASEL::stand(GUI::Handle page) {
  const String board = VIEWS::ROLL::board();
  const Whole mode = VIEWS::ROLL::MODE::held();
  const Flag pencil = mode == VIEWS::ROLL::MODE::DRAW;
  VIEWS::draw(
    pencil
      ? GUI::SAC::STROKE::
          Mode{board.c_str(), ::MODE, {::cell(), shallow()}, GUI::SAC::STROKE::Mode::BOARD}
      : GUI::SAC::STROKE::Mode{});
  GUI::SAC::CARRY::watch(
    page, mode == VIEWS::ROLL::MODE::SELECT ? VIEWS::ROLL::watched()
                                            : GUI::SAC::CARRY::Watch{});
}

void SOUND::VIEWS::ROLL::EASEL::doors() {
  if (!VIEWS::TOOLS::serves()) return;
  const GUI::Handle page = VIEWS::TOOLS::page();
  for (const ::Door &door : ::DOORS)
    if (GUI::GET::clicked(page, door.id)) MODE::take(door.mode);
  for (const ::Door &door : ::DOORS)
    GUI::set(
      page, door.id,
      GUI::Style{door.mode == MODE::held() ? ::MARKED : ::PLAIN});
  for (STRING::Hot tool : ::NOTES)
    GUI::set(page, tool, GUI::Visibility{!MODE::editing()});
  for (STRING::Hot tool : ::SONG)
    GUI::set(page, tool, GUI::Visibility{MODE::editing()});
  for (STRING::Hot tool : ::CHANGES)
    GUI::set(page, tool, GUI::Visibility{MODE::editing() && !papered()});
}
