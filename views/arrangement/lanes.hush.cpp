// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>
#include <island/gui/tip.hpp>

#include "../../boards.hpp"
#include "lanes.internal.hpp"
#include "tracks.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot MUTE = "mute";
constexpr STRING::Hot SOLO = "solo";
constexpr STRING::Hot MUTES = "lane.mute", SOLOS = "lane.solo";

VIEWS::Sided<Vector<String>> stood;
VIEWS::Sided<Whole> born;

auto doors(const String &id) -> VIEWS::TRACKS::Hushed {
  return {id + "." + ::MUTE, id + "." + ::SOLO};
}

void door(const String &id, STRING::Hot letter) {
  const GUI::Handle page = VIEWS::document();
  BOARDS::place(
    page, VIEWS::ARRANGEMENT::board().c_str(), "button", id, {},
    {VIEWS::ARRANGEMENT::SIDE, VIEWS::ARRANGEMENT::SIDE});
  GUI::NGA::set(page, id.c_str(), GUI::NGA::Pinned{GUI::NGA::Pinned::ACROSS});
  GUI::set(page, id.c_str(), GUI::Depth{VIEWS::ARRANGEMENT::CREST});
  GUI::set(page, id.c_str(), GUI::Text{TEXT::get(letter)});
  GUI::set(page, id.c_str(), GUI::Size{VIEWS::ARRANGEMENT::FLOOR});
  GUI::TIP::note(page, id.c_str(), TEXT::get(String(letter) + GUI::TIP::HINT));
}

void build(const Vector<VIEWS::ARRANGEMENT::Stand> &stands) {
  const GUI::Handle page = VIEWS::document();
  for (Whole row = stands.size(); row < ::stood().size(); ++row) {
    GUI::NODES::remove(page, ::doors(::stood()[row]).mute.c_str());
    GUI::NODES::remove(page, ::doors(::stood()[row]).solo.c_str());
  }
  for (Whole row = ::stood().size(); row < stands.size(); ++row) {
    ::door(::doors(stands[row].id).mute, ::MUTES);
    ::door(::doors(stands[row].id).solo, ::SOLOS);
  }
}

void seat(const String &id, Float across, Whole row, Flag shown) {
  namespace BOARD = VIEWS::ARRANGEMENT;
  const GUI::Handle page = VIEWS::document();
  const Float down =
    BOARD::rail(row) + BOARD::HEAD::DOORS + BOARD::HEAD::CENTRED;
  const Float side = shown ? BOARD::SIDE : 0.0f;
  GUI::set(page, id.c_str(), GUI::Position{across, down});
  GUI::set(page, id.c_str(), GUI::Extent{side, side});
  GUI::set(page, id.c_str(), GUI::Visibility{shown});
}

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::hushes(const Vector<Stand> &stands) {
  if (VIEWS::reborn(::born())) ::stood().clear();
  if (stands.size() != ::stood().size()) ::build(stands);
  ::stood().clear();
  for (Whole row = 0; row < stands.size(); ++row) {
    const TRACKS::Hushed doors = ::doors(stands[row].id);
    ::stood().push_back(stands[row].id);
    ::seat(doors.mute, HEAD::MUTE, row, stands[row].laden);
    ::seat(doors.solo, HEAD::SOLO, row, stands[row].laden);
    TRACKS::hush(document(), doors, stands[row].track, stands[row].lane);
  }
}
