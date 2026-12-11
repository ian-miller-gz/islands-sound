// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "../views.weights.hpp"
#include "piano.pips.hpp"
#include "piano.weights.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;

constexpr Float STILL = 0.0f;

auto zoomed() -> GUI::NGA::Zoom {
  return GUI::NGA::GET::zoom(VIEWS::document(), ROLL::board().c_str());
}

auto over(Float face, Float zoom) -> Float {
  return zoom <= ::STILL ? face : face / zoom;
}

auto whole(Float units, Float zoom) -> Float {
  if (zoom <= ::STILL) return VIEWS::WEIGHTS::whole(units);
  return VIEWS::WEIGHTS::whole(units * zoom) / zoom;
}

}  // namespace

auto SOUND::VIEWS::ROLL::WEIGHTS::drawn(Float spaces) -> Float {
  return VIEWS::WEIGHTS::whole(spaces * SPACE);
}

auto SOUND::VIEWS::ROLL::WEIGHTS::drawn(Across weight) -> Float {
  return ::whole(weight.spaces * SPACE, ::zoomed().value);
}

auto SOUND::VIEWS::ROLL::WEIGHTS::drawn(Down weight) -> Float {
  return ::whole(weight.spaces * SPACE, ::zoomed().down);
}

auto SOUND::VIEWS::ROLL::WEIGHTS::drawn(Face weight) -> Float {
  return ::whole(weight.units, ::zoomed().value);
}

auto SOUND::VIEWS::ROLL::WEIGHTS::hair() -> Float {
  return ::over(VIEWS::WEIGHTS::hair(), ::zoomed().value);
}

auto SOUND::VIEWS::ROLL::WEIGHTS::seated(Float y) -> Float {
  const GUI::Handle page = VIEWS::document();
  const String id = board();
  const Float pan = GUI::NGA::GET::pan(page, id.c_str()).y;
  const Float top = GUI::GET::origin(page, id.c_str()).y;
  const Float down = ::zoomed().down;
  if (down <= ::STILL) return y;
  const Float face = top + (y - pan) * down;
  return pan + (VIEWS::WEIGHTS::snapped(face) - top) / down;
}
