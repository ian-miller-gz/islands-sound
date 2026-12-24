// SPDX-License-Identifier: AGPL-3.0-or-later
#include <optional>

#include "views.kept.hpp"
#include "views.split.internal.hpp"
#include "views.tools.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot X = "tools.x";
constexpr STRING::Hot Y = "tools.y";
constexpr STRING::Hot DOCKED = "tools.docked";
constexpr STRING::Hot FOLDED = "tools.folded";
constexpr STRING::Hot EARLIER[] = {"arranger.upper.x", "arranger.upper.y"};

auto fetched(const FIELDS::Map &face, STRING::Hot x, STRING::Hot y)
  -> std::optional<GUI::Position> {
  GUI::Position at = VIEWS::TOOLS::GET::place();
  const Flag across = VIEWS::KEPT::number(face, x, at.x);
  const Flag down = VIEWS::KEPT::number(face, y, at.y);
  if (!across || !down) return std::nullopt;
  return at;
}

auto moved(GUI::Position at) -> GUI::Position {
  const GUI::Handle page = VIEWS::TOOLS::page();
  const GUI::Extent margin = GUI::GET::extent(page, VIEWS::SPLIT::MAIN);
  const GUI::Position origin = GUI::GET::position(page, VIEWS::SPLIT::MAIN);
  return {at.x - margin.w, at.y + origin.y};
}

}  // namespace

void SOUND::VIEWS::TOOLS::keep(FIELDS::Map &face) {
  const GUI::Position at = GET::place();
  face[::X] = at.x;
  face[::Y] = at.y;
  face[::DOCKED] = Whole{GET::docked()};
  face[::FOLDED] = Whole{GET::creased()};
}

void SOUND::VIEWS::TOOLS::restore(const FIELDS::Map &face) {
  Whole docked = 0;
  dock(VIEWS::KEPT::number(face, ::DOCKED, docked) && docked != 0);
  Whole folded = 0;
  fold(VIEWS::KEPT::number(face, ::FOLDED, folded) && folded != 0);
  if (const auto at = ::fetched(face, ::X, ::Y)) return place(*at);
  if (const auto at = ::fetched(face, ::EARLIER[0], ::EARLIER[1]))
    place(::moved(*at));
}
