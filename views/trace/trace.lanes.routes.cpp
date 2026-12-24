// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../kind.hpp"
#include "../../text.hpp"
#include "../../timeline.hpp"
#include "../views.automate.hpp"
#include "../views.letters.hpp"
#include "../views.routes.hpp"
#include "trace.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot PATTERN = "lanerow";
constexpr STRING::Hot KIND = "kind";
constexpr STRING::Hot WARN = "warn";
constexpr STRING::Hot TINT = "tint";
constexpr STRING::Hot PLATE = "plate";
constexpr Float GAP = 2.0f;

auto part(const String &stem, STRING::Hot name) -> String {
  return stem + "." + name;
}

void warned(GUI::Handle page, const String &cell, Flag lost) {
  const String kind = ::part(cell, ::KIND);
  const String pattern = ::part(::PATTERN, ::KIND);
  const GUI::Position at = GUI::GET::position(page, pattern.c_str());
  const Float glyph =
    GUI::GET::extent(page, ::part(::PATTERN, ::WARN).c_str()).w;
  const Float east = lost ? glyph + ::GAP : 0.0f;
  GUI::set(page, kind.c_str(), GUI::Position{at.x + east, at.y});
  GUI::set(page, ::part(cell, ::WARN).c_str(), GUI::Visibility{lost});
}

auto kinded(Whole track, Whole lane, Whole kind) -> String {
  const String shown = TEXT::get(KIND::shown(kind));
  return VIEWS::AUTOMATE::titled(track, lane) == shown ? String() : shown;
}

}  // namespace

void SOUND::VIEWS::TRACE::routes(
  GUI::Handle page, const String &cell, Whole track, Whole lane) {
  const Whole kind = TIMELINE::held().tracks[track].lanes[lane].kind;
  const String tint = String(::PLATE) + KIND::spoken(kind);
  GUI::set(page, ::part(cell, ::TINT).c_str(), GUI::Style{tint.c_str()});
  const Route route = routed(track, lane);
  ::warned(page, cell, route.lost);
  const String id = ::part(cell, ::KIND);
  if (GRAPH::at(TIMELINE::held().tracks[track].lanes[lane].map) != NONE)
    LETTERS::fit(page, id.c_str(), String());
  else if (KIND::channelled(kind))
    LETTERS::fit(page, id.c_str(), said(route, page, id.c_str()));
  else
    GUI::set(page, id.c_str(), GUI::Text{::kinded(track, lane, kind)});
}
