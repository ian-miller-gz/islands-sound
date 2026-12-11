// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>
#include <island/gui/tip.hpp>

#include "../../boards.hpp"
#include "lanes.internal.hpp"
#include "tracks.internal.hpp"

namespace {
using namespace SOUND;
namespace BOARD = SOUND::VIEWS::ARRANGEMENT;

constexpr STRING::Hot MUTE = "mute", SOLO = "solo";
constexpr STRING::Hot MUTES = "ribbon.mute", SOLOS = "ribbon.solo";

auto doors(Whole row) -> VIEWS::TRACKS::Hushed {
  const String id = BOARD::ribbon(row);
  return {id + "." + ::MUTE, id + "." + ::SOLO};
}

void door(GUI::Handle page, const String &id, STRING::Hot key) {
  BOARDS::place(
    page, BOARD::board().c_str(), "button", id, {}, {BOARD::SIDE, BOARD::SIDE});
  GUI::NGA::set(page, id.c_str(), GUI::NGA::Pinned{GUI::NGA::Pinned::ACROSS});
  GUI::set(page, id.c_str(), GUI::Depth{BOARD::CREST});
  GUI::set(page, id.c_str(), GUI::Text{TEXT::get(key)});
  GUI::set(page, id.c_str(), GUI::Size{BOARD::FLOOR});
  GUI::TIP::note(page, id.c_str(), TEXT::get(String(key) + GUI::TIP::HINT));
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::hushers(Whole row) -> Vector<String> {
  const TRACKS::Hushed hushed = ::doors(row);
  return {hushed.mute, hushed.solo};
}

void SOUND::VIEWS::ARRANGEMENT::hang(Whole row) {
  const GUI::Handle page = VIEWS::document();
  ::door(page, ::doors(row).mute, ::MUTES);
  ::door(page, ::doors(row).solo, ::SOLOS);
}

void SOUND::VIEWS::ARRANGEMENT::hushes(const Ribbon &run, Whole row) {
  const GUI::Handle page = VIEWS::document();
  const TRACKS::Hushed hushed = ::doors(row);
  const Float down = run.top + (TITLE - SIDE) / 2.0f;
  GUI::set(page, hushed.mute.c_str(), GUI::Position{HEAD::MUTE, down});
  GUI::set(page, hushed.solo.c_str(), GUI::Position{HEAD::SOLO, down});
  TRACKS::hush(page, hushed, run.track, NONE);
}
