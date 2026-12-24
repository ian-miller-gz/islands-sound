// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>
#include <island/gui/tip.hpp>

#include "../../boards.hpp"
#include "../../graph.hpp"
#include "../../stage.hpp"
#include "../../timeline.hpp"
#include "../levels/levels.hpp"
#include "../views.tooltips.hpp"
#include "lanes.internal.hpp"

namespace {
using namespace SOUND;
namespace BOARD = SOUND::VIEWS::ARRANGEMENT;
namespace LEVELS = SOUND::VIEWS::LEVELS;

constexpr STRING::Hot VOLUME = ".volume", PAN = ".pan", METER = ".meter";
constexpr STRING::Hot VOLUMES = "ribbon.volume", PANS = "mixer.pan";
constexpr Float AIR = 6.0f;
constexpr Float WEST = BOARD::GUTTER + AIR;
constexpr Float WIDE = 72.0f;
constexpr GUI::Extent BARS = {64.0f, 9.0f};
constexpr Float CLIPS = 240.0f;
constexpr Float LEAST = WEST + 2.0f * (WIDE + AIR) + BARS.w + CLIPS;
constexpr Float HALF = 2.0f;

void pin(GUI::Handle page, const String &id) {
  GUI::NGA::set(page, id.c_str(), GUI::NGA::Pinned{GUI::NGA::Pinned::ACROSS});
  GUI::set(page, id.c_str(), GUI::Depth{BOARD::CREST});
}

void cell(GUI::Handle page, const String &id, STRING::Hot hint) {
  BOARDS::place(
    page, BOARD::board().c_str(), "dial", id, {}, {::WIDE, BOARD::SIDE});
  GUI::set(page, id.c_str(), GUI::Size{BOARD::FLOOR});
  GUI::TIP::note(page, id.c_str(), VIEWS::TOOLTIPS::filled(hint));
  ::pin(page, id);
}

auto shown(GUI::Handle page, const BOARD::Ribbon &run) -> Flag {
  const String board = BOARD::board();
  const GUI::Extent sight = GUI::GET::measured(page, board.c_str());
  const Float north = GUI::NGA::GET::pan(page, board.c_str()).y;
  return sight.w >= ::LEAST && run.top + BOARD::TITLE > north &&
         run.top < north + sight.h &&
         GRAPH::rooted(TIMELINE::held().tracks[run.track].root);
}

void seat(GUI::Handle page, const String &id, Float west, Float down) {
  GUI::set(page, id.c_str(), GUI::Position{west, down});
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::LEVEL::doors(Whole row) -> Vector<String> {
  const String id = ribbon(row);
  return {id + ::VOLUME, id + ::PAN, id + ::METER};
}

void SOUND::VIEWS::ARRANGEMENT::LEVEL::hang(Whole row) {
  const GUI::Handle page = VIEWS::document();
  const String id = ribbon(row);
  ::cell(page, id + ::VOLUME, ::VOLUMES);
  ::cell(page, id + ::PAN, ::PANS);
  LEVELS::BARS::build(page, board(), id + ::METER);
  ::pin(page, id + ::METER);
}

void SOUND::VIEWS::ARRANGEMENT::LEVEL::run(const Ribbon &run, Whole row) {
  const GUI::Handle page = VIEWS::document();
  const Flag on = ::shown(page, run);
  for (const String &id : doors(row))
    GUI::set(page, id.c_str(), GUI::Visibility{on});
  if (!on) return;
  const String id = ribbon(row), root = TIMELINE::held().tracks[run.track].root;
  const Float down = run.top + (TITLE - SIDE) / ::HALF;
  ::seat(page, id + ::VOLUME, ::WEST, down);
  ::seat(page, id + ::PAN, ::WEST + ::WIDE + ::AIR, down);
  ::seat(
    page, id + ::METER, ::WEST + ::HALF * (::WIDE + ::AIR),
    run.top + (TITLE - ::BARS.h) / ::HALF);
  LEVELS::cell(page, id + ::VOLUME, LEVELS::address(root, STAGE::VOLUME));
  LEVELS::cell(page, id + ::PAN, LEVELS::address(root, STAGE::PAN));
  LEVELS::BARS::draw(
    page, id + ::METER, {.size = ::BARS, .across = true}, LEVELS::meter(root));
}
