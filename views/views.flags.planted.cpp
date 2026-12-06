// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.flags.hpp"
#include "views.internal.hpp"

namespace {
using namespace SOUND;

constexpr Float ORIGIN = 0.0f;

}  // namespace

auto SOUND::VIEWS::region(const String &strip) -> String {
  return strip.substr(0, strip.rfind('.'));
}

auto SOUND::VIEWS::planted(const String &strip, const String &id, Flag closing)
  -> Float {
  const GUI::Handle page = document();
  const GUI::Position at = GUI::GET::position(page, id.c_str());
  const Float wide = GUI::GET::extent(page, id.c_str()).w;
  const Float west = GUI::GET::position(page, strip.c_str()).x;
  return at.x - west + (closing ? wide : ::ORIGIN);
}
