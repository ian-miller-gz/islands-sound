// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../commands.hpp"
#include "../../kind.hpp"
#include "../../text.hpp"
#include "../../timeline.hpp"
#include "trace.internal.hpp"

namespace {
using namespace SOUND;
namespace TRACE = SOUND::VIEWS::TRACE;

constexpr STRING::Hot NAMED = "name";
constexpr STRING::Hot KIND = "kind";
constexpr STRING::Hot EDIT = "edit";
constexpr STRING::Hot SHED = "shed";
constexpr STRING::Hot KINDS = "trace.kind";

Whole adding = KIND::AUDIO;

void grown(GUI::Handle page, Whole track) {
  if (!GUI::GET::clicked(page, TRACE::GROW)) return;
  COMMANDS::laned(track, ::adding);
}

auto acted(GUI::Handle page, const String &cell, Whole track, Whole lane)
  -> Flag {
  if (GUI::GET::clicked(page, (cell + "." + ::EDIT).c_str())) {
    TRACE::edit(track, lane);
    return false;
  }
  if (!GUI::GET::clicked(page, (cell + "." + ::SHED).c_str())) return false;
  return TRACE::shed(track, lane);
}

void rowed(GUI::Handle page, Whole track) {
  const Vector<ARRANGEMENT::TRACK::Lane> &lanes =
    TIMELINE::held().tracks[track].lanes;
  GUI::set(page, TRACE::LANES, GUI::Rows{lanes.size()});
  const Whole first = GUI::GET::first(page, TRACE::LANES);
  for (Whole row = 0; first + row < lanes.size(); ++row) {
    const String cell = std::format("{}.{}", TRACE::LANES, row);
    if (!GUI::GET::visibility(page, cell.c_str())) break;
    if (::acted(page, cell, track, first + row)) return;
    GUI::set(
      page, (cell + "." + ::NAMED).c_str(), GUI::Text{lanes[first + row].name});
    const Whole kind = lanes[first + row].kind;
    const Flag plain = KIND::spoken(kind) == lanes[first + row].name;
    GUI::set(
      page, (cell + "." + ::KIND).c_str(),
      GUI::Text{plain ? String() : TEXT::get(KIND::shown(kind))});
    TRACE::routes(page, cell, track, first + row);
    TRACE::rested(page, cell, lanes[first + row].kind);
  }
}

}  // namespace

auto SOUND::VIEWS::TRACE::adding() -> Whole { return ::adding; }

void SOUND::VIEWS::TRACE::lanes() {
  const GUI::Handle page = document();
  const Whole track = attended();
  kinded(page, KINDED, ::KINDS, ::adding);
  if (track == NONE) {
    GUI::set(page, LANES, GUI::Rows{0});
    return;
  }
  shedding();
  ::rowed(page, track);
  ::grown(page, track);
  asked(page);
  marked(page);
}
