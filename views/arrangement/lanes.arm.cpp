// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../control.hpp"
#include "lanes.internal.hpp"

namespace {
using namespace SOUND;

constexpr Float CARET = 12.0f;
constexpr Float DOTTED = 24.0f;
constexpr Float SPECK = 16.0f;
constexpr Float HALF = 0.5f;
constexpr Float TWICE = 2.0f;
constexpr STRING::Hot ARMED = "arm";
constexpr STRING::Hot MARKED = "arming";
constexpr STRING::Hot PLAIN = "arm";
constexpr STRING::Hot DOT = "●";
constexpr Whole TAKEN[] = {KIND::AUDIO, KIND::NOTES, KIND::LOGIC, KIND::CONTROL};

auto driving(Whole track, Whole lane) -> Flag {
  return CONTROL::reel().armed && CONTROL::driven() == track &&
         CONTROL::laned() == lane;
}

auto arming(Whole track, Whole lane) -> Flag {
  const Whole armed = CONTROL::laned();
  return CONTROL::reel().armed && CONTROL::driven() == track &&
         (armed == NONE || armed == lane);
}

auto takes(const VIEWS::ARRANGEMENT::Stand &stand) -> Flag {
  return std::ranges::any_of(::TAKEN, [&](Whole kind) {
    return String(stand.kind) == KIND::spoken(kind);
  });
}

void armed(
  GUI::Handle page, const VIEWS::ARRANGEMENT::Stand &stand, Whole row) {
  namespace BOARD = VIEWS::ARRANGEMENT;
  const String id = BOARD::armer(stand.id);
  const Float side = stand.laden ? BOARD::ARM : BOARD::CABLE;
  const Float west = BOARD::GUTTER - ::CARET - BOARD::ARM -
                     BOARD::INSET * ::TWICE + (BOARD::ARM - side) * ::HALF;
  const Float north = BOARD::rail(row) +
                      (stand.laden ? BOARD::CURB + BOARD::PAD : 0.0f);
  GUI::set(page, id.c_str(), GUI::Position{west, north});
  GUI::set(page, id.c_str(), GUI::Extent{side, side});
  GUI::set(page, id.c_str(), GUI::Text{String(::DOT)});
  GUI::set(
    page, id.c_str(), GUI::Size{stand.laden ? ::DOTTED : ::SPECK});
  GUI::set(page, id.c_str(), GUI::Visibility{stand.laden || ::takes(stand)});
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
  if (::driving(stand.track, stand.lane)) return CONTROL::arm(false);
  CONTROL::drive(stand.track, stand.lane);
  CONTROL::arm(true);
}
