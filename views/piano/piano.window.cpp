// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/nga.hpp>
#include <island/gui/window.hpp>

#include "../views.split.regions.hpp"
#include "piano.internal.hpp"
#include "piano.notation.hpp"
#include "piano.paper.hpp"
#include "piano.places.hpp"

namespace {

constexpr Float ORIGIN = 0.0f;
constexpr STRING::Hot RULER = "ruler";
constexpr Float CLOSEST = 32.0f;
constexpr Float TALLEST = 4.0f;
constexpr Float LOWEST = 0.25f;

SOUND::VIEWS::Sided<Float> kept = {
  {SOUND::VIEWS::ROLL::RAILED, SOUND::VIEWS::ROLL::RAILED}};

auto widest() -> Float {
  Float wide = ::ORIGIN;
  for (const SOUND::VIEWS::ROLL::SYSTEMS::System &one :
       SOUND::VIEWS::ROLL::SYSTEMS::GET::systems())
    wide = std::max(wide, one.wide);
  return wide;
}

auto shut() -> Float {
  namespace SPLIT = SOUND::VIEWS::SPLIT;
  const GUI::Handle page = SOUND::VIEWS::document();
  const Float seen =
    GUI::GET::measured(page, SOUND::VIEWS::ROLL::board().c_str()).h;
  if (!SPLIT::open()) return seen;
  const Whole region = SOUND::VIEWS::beneath() ? SPLIT::BELOW : SPLIT::UPPER;
  return seen + SPLIT::depth(SPLIT::UPPER) + SPLIT::height() -
         SPLIT::depth(region);
}

}  // namespace

auto SOUND::VIEWS::ROLL::resting() -> Float {
  return std::clamp(SYSTEMS::fit(::shut()), ::LOWEST, ::TALLEST);
}

auto SOUND::VIEWS::ROLL::window() -> GUI::Extent {
  const GUI::Handle page = document();
  const String id = board();
  return GUI::SAC::WINDOW::seen(
    GUI::GET::measured(page, id.c_str()),
    GUI::NGA::GET::zoom(page, id.c_str()));
}

auto SOUND::VIEWS::ROLL::least() -> GUI::Extent {
  if (GET::staffed()) return {::LOWEST, ::LOWEST};
  const GUI::Extent seen = GUI::GET::measured(document(), board().c_str());
  const Float wide = GUI::SAC::WINDOW::least(seen.w, ::widest());
  return {wide, GUI::SAC::WINDOW::least(seen.h, ROWS::deep())};
}

auto SOUND::VIEWS::ROLL::most() -> GUI::Extent {
  if (GET::staffed()) return {::TALLEST, ::TALLEST};
  return {::CLOSEST, ::TALLEST};
}

auto SOUND::VIEWS::ROLL::split() -> Flag { return !GET::staffed(); }

auto SOUND::VIEWS::ROLL::scaled() -> Float {
  return GUI::NGA::GET::zoom(document(), board().c_str()).value;
}

void SOUND::VIEWS::ROLL::bound() {
  const GUI::Handle page = document();
  const String id = board();
  const Float walled = GUI::NGA::GET::bounds(page, id.c_str()).west;
  const GUI::NGA::Pan pan = GUI::NGA::GET::pan(page, id.c_str());
  const Float west = -margin() / scaled();
  const Float east = SYSTEMS::GET::wrapped() ? west : GUI::NGA::Bounds::NONE;
  GUI::NGA::set(
    page, id.c_str(),
    GUI::NGA::Bounds{west, east, ::ORIGIN, SYSTEMS::GET::deep()});
  if (margin() > ::kept() && pan.x == walled)
    GUI::NGA::set(page, id.c_str(), GUI::NGA::Pan{west, pan.y});
  ::kept() = margin();
}

auto SOUND::VIEWS::ROLL::strip() -> String {
  return String(face().name) + "." + ::RULER;
}
