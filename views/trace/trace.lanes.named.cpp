// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../graph.hpp"
#include "../../timeline.hpp"
#include "../views.automate.hpp"
#include "../views.letters.hpp"
#include "trace.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot NAME = "lanerow.name", KIND = "lanerow.kind";
constexpr STRING::Hot NAMED = ".name";

auto roomy(GUI::Handle page) -> Float {
  return GUI::GET::position(page, ::KIND).x -
         GUI::GET::position(page, ::NAME).x + GUI::GET::extent(page, ::KIND).w;
}

}  // namespace

void SOUND::VIEWS::TRACE::named(
  GUI::Handle page, const String &cell, Whole track, Whole lane) {
  const String id = cell + ::NAMED;
  const ARRANGEMENT::TRACK::Lane &held =
    TIMELINE::held().tracks[track].lanes[lane];
  const Flag mapped = GRAPH::at(held.map) != NONE;
  GUI::Extent box = GUI::GET::extent(page, ::NAME);
  if (mapped) box.w = ::roomy(page);
  GUI::set(page, id.c_str(), box);
  LETTERS::fit(page, id.c_str(), AUTOMATE::titled(track, lane));
}
