// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.flags.hpp"
#include "views.internal.hpp"

namespace {
using namespace SOUND;

constexpr Float ORIGIN = 0.0f;
constexpr Float HALVED = 2.0f;

}  // namespace

auto SOUND::VIEWS::region(const String &strip) -> String {
  return strip.substr(0, strip.rfind('.'));
}

auto SOUND::VIEWS::planted(const String &strip, const String &id, Flag closing)
  -> GUI::Position {
  const GUI::Handle page = document();
  const GUI::Position at = GUI::GET::position(page, id.c_str());
  const Float wide = GUI::GET::extent(page, id.c_str()).w;
  const GUI::Position seat = GUI::GET::position(page, strip.c_str());
  const String pole = id + "." + MAST;
  const Float stem = GUI::GET::position(page, pole.c_str()).y +
                     GUI::GET::extent(page, pole.c_str()).h / ::HALVED;
  return {at.x - seat.x + (closing ? wide : ::ORIGIN), at.y + stem - seat.y};
}
