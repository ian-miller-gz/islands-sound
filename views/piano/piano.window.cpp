// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/nga.hpp>
#include <island/gui/window.hpp>

#include "piano.internal.hpp"
#include "piano.notation.hpp"
#include "piano.paper.hpp"
#include "piano.places.hpp"
#include "piano.rail.hpp"

namespace {

constexpr Float ORIGIN = 0.0f;
constexpr STRING::Hot RULER = "ruler";
const SOUND::CONSTANTS::Constant CLOSEST{
  "piano.zoom.closest", "Closest roll zoom across", 32.0f, 8.0f, 128.0f};
const SOUND::CONSTANTS::Constant TALLEST{
  "piano.zoom.tallest", "Closest roll zoom down", 4.0f, 1.0f, 16.0f};
constexpr Float LOWEST = 0.25f;
constexpr Float PAGED = 0.4f, EVEN = 1.0f;

auto widest() -> Float {
  Float wide = ::ORIGIN;
  for (const SOUND::VIEWS::ROLL::SYSTEMS::System &one :
       SOUND::VIEWS::ROLL::SYSTEMS::GET::systems())
    wide = std::max(wide, one.wide);
  return wide;
}

}  // namespace

auto SOUND::VIEWS::ROLL::resting() -> Float {
  return papered() ? ::PAGED : ::EVEN;
}

auto SOUND::VIEWS::ROLL::margin() -> Float {
  return papered() ? ::ORIGIN : RAILED;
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

auto SOUND::VIEWS::ROLL::strip() -> String {
  return String(face().name) + "." + ::RULER;
}
