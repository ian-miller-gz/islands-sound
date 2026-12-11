// SPDX-License-Identifier: AGPL-3.0-or-later
#include "piano.pips.hpp"
#include "piano.places.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;

constexpr Float FULL = ROLL::SPACE * ROLL::STAFF::SCALE;
constexpr Float ENGRAVED = 1.0f;

}  // namespace

auto SOUND::VIEWS::ROLL::HEADS::side() -> Float { return ::FULL; }

void SOUND::VIEWS::ROLL::HEADS::sized(
  GUI::Handle page, Whole row, Float aside) {
  const String id = named(row, HEAD);
  GUI::set(page, id.c_str(), GUI::Position{HEAD.at.x + aside, HEAD.at.y});
  GUI::set(page, id.c_str(), HEAD.size);
  GUI::set(page, id.c_str(), GUI::Size{HEAD.letter});
  const String sign = named(row, SIGN);
  if (GUI::GET::visibility(page, sign.c_str())) {
    GUI::set(page, sign.c_str(), GUI::Position{SIGN.at.x + aside, SIGN.at.y});
    GUI::set(page, sign.c_str(), SIGN.size);
    GUI::set(page, sign.c_str(), GUI::Size{SIGN.letter});
  }
  if (GUI::GET::visibility(page, named(row, LEDGER).c_str()))
    ruled(page, row, ::ENGRAVED, aside);
}
