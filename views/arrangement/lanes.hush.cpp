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

VIEWS::Sided<VIEWS::Pool> pool;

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

void hung(const String &id) {
  ::door(::doors(id).mute, ::MUTES);
  ::door(::doors(id).solo, ::SOLOS);
}

void dropped(const String &id) {
  const GUI::Handle page = VIEWS::document();
  GUI::NODES::remove(page, ::doors(id).mute.c_str());
  GUI::NODES::remove(page, ::doors(id).solo.c_str());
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
  pooled(::pool(), stands.size(), {::hung, ::dropped});
  for (Whole row = 0; row < stands.size(); ++row) {
    const TRACKS::Hushed doors = ::doors(stands[row].id);
    ::seat(doors.mute, HEAD::MUTE, row, stands[row].laden);
    ::seat(doors.solo, HEAD::SOLO, row, stands[row].laden);
    TRACKS::hush(document(), doors, stands[row].track, stands[row].lane);
  }
}
