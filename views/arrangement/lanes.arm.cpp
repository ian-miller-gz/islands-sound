// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui.hpp>

#include "../../control.hpp"
#include "../lane/lane.mark.hpp"
#include "lanes.internal.hpp"

namespace {
using namespace SOUND;

constexpr Float FILL = 0.85f;
constexpr Float DOTTED = VIEWS::ARRANGEMENT::ARM * FILL;
constexpr STRING::Hot ARMED = "arm";
constexpr STRING::Hot MARKED = "arming";
constexpr STRING::Hot PLAIN = "arm";
constexpr STRING::Hot DOT = "●";

auto arming(Whole track, Whole lane) -> Flag {
  return CONTROL::reel().armed &&
         std::ranges::any_of(CONTROL::arms(), [&](const CONTROL::Arm &arm) {
           return arm.track == track && (arm.lane == NONE || arm.lane == lane);
         });
}

void armed(
  GUI::Handle page, const VIEWS::ARRANGEMENT::Stand &stand, Whole row) {
  namespace BOARD = VIEWS::ARRANGEMENT;
  const String id = BOARD::armer(stand.id);
  const Flag shown = VIEWS::LANE::records(KIND::meant(stand.kind));
  const Float side = shown ? (stand.laden ? BOARD::ARM : BOARD::CABLE) : 0.0f;
  const Float west =
    stand.laden ? BOARD::HEAD::RECORD : BOARD::HEAD::EAST - BOARD::CABLE;
  const Float north =
    BOARD::rail(row) + (stand.laden ? BOARD::HEAD::DOORS : 0.0f);
  GUI::set(page, id.c_str(), GUI::Position{west, north});
  GUI::set(page, id.c_str(), GUI::Extent{side, side});
  GUI::set(page, id.c_str(), GUI::Text{String(::DOT)});
  const Float speck = BOARD::CABLE * ::FILL;
  GUI::set(page, id.c_str(), GUI::Size{stand.laden ? ::DOTTED : speck});
  GUI::set(page, id.c_str(), GUI::Visibility{shown});
  GUI::set(
    page, id.c_str(),
    GUI::Style{::arming(stand.track, stand.lane) ? ::MARKED : ::PLAIN});
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::armer(const String &id) -> String {
  return id + "." + ::ARMED;
}

void SOUND::VIEWS::ARRANGEMENT::arms(const Vector<Stand> &stands) {
  const GUI::Handle page = document();
  for (Whole row = 0; row < stands.size(); ++row)
    ::armed(page, stands[row], row);
}

void SOUND::VIEWS::ARRANGEMENT::arm(const Stand &stand) {
  const CONTROL::Arm one = {.track = stand.track, .lane = stand.lane};
  const Flag armed = CONTROL::reel().armed;
  Vector<CONTROL::Arm> arms = armed && GUI::GET::chorded(document()).shift
                                ? CONTROL::arms()
                                : Vector<CONTROL::Arm>();
  const Flag alone = armed && CONTROL::arms() == Vector<CONTROL::Arm>{one};
  if (alone) return CONTROL::arm(false);
  if (std::erase(arms, one) == 0) arms.push_back(one);
  CONTROL::drive(arms);
  CONTROL::arm(true);
}
