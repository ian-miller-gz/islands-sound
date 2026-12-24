// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include <island/gui/seat.hpp>

#include "../../history.hpp"
#include "../../inventory.hpp"
#include "../../timeline.hpp"
#include "arrangement.internal.hpp"
#include "boxes.internal.hpp"
#include "keys.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot FIELD = "arrangement.rename";
constexpr STRING::Hot REGION = "arrangement";
constexpr STRING::Hot LABEL = ".label";

struct Seat {
  String root;
  Whole lane = NONE;
  SOUND::ARRANGEMENT::TRACK::LANE::Clip span;
};

Seat held;
String label;
Flag fresh = false;

auto same(
  const SOUND::ARRANGEMENT::TRACK::LANE::Clip &one,
  const SOUND::ARRANGEMENT::TRACK::LANE::Clip &two) -> Flag {
  return one.stock == two.stock && one.at == two.at && one.from == two.from &&
         one.frames == two.frames;
}

void named(const String &name) {
  const Vector<SOUND::ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  for (Whole track = 0; track < tracks.size(); ++track) {
    if (tracks[track].root != ::held.root) continue;
    const Vector<SOUND::ARRANGEMENT::TRACK::LANE::Clip> spans =
      TIMELINE::spans(track, ::held.lane);
    for (Whole at = 0; at < spans.size(); ++at) {
      if (!::same(spans[at], ::held.span)) continue;
      SOUND::ARRANGEMENT::TRACK::LANE::Clip worn = spans[at];
      if (TIMELINE::called(INVENTORY::held(), worn) == name) return;
      worn.name = name;
      if (TIMELINE::span(track, ::held.lane, at, worn))
        HISTORY::record(
          {.act = "rename",
           .verb = Edit::CHANGED,
           .placements = {{track, ::held.lane, at, worn, spans[at]}}});
      return;
    }
  }
}

void lowered(GUI::Handle page) {
  GUI::set(page, ::FIELD, GUI::Visibility{false});
  if (GUI::GET::editing(page) == ::FIELD) GUI::edit(page, "");
  if (!::label.empty()) GUI::set(page, ::label.c_str(), GUI::Visibility{true});
  ::held = {};
  ::label.clear();
}

void seated(GUI::Handle page, Whole row) {
  const String board = VIEWS::ARRANGEMENT::board();
  ::label = GUI::SAC::SEAT::named(board.c_str(), row) + ::LABEL;
  const GUI::Position at = GUI::GET::origin(page, ::label.c_str());
  const GUI::Position corner = GUI::GET::origin(page, ::REGION);
  GUI::set(page, ::FIELD, GUI::Position{at.x - corner.x, at.y - corner.y});
  GUI::set(page, ::label.c_str(), GUI::Visibility{false});
}

void taken(GUI::Handle page) {
  const String name = GUI::GET::text(page, ::FIELD);
  if (!name.empty()) ::named(name);
  ::lowered(page);
}

}  // namespace

void SOUND::VIEWS::ARRANGEMENT::rename(GUI::Handle page, Whole row) {
  if (row >= boxes().size()) return;
  if (!::label.empty()) ::lowered(page);
  const Box &box = boxes()[row];
  const Vector<SOUND::ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  const Vector<SOUND::ARRANGEMENT::TRACK::LANE::Clip> &spans =
    TIMELINE::spans(box.track, box.lane);
  if (box.track >= tracks.size() || box.placement >= spans.size()) return;
  const String name = TIMELINE::called(INVENTORY::held(), spans[box.placement]);
  ::held = {tracks[box.track].root, box.lane, spans[box.placement]};
  ::fresh = true;
  ::seated(page, row);
  GUI::set(page, ::FIELD, GUI::Text{name});
  GUI::set(page, ::FIELD, GUI::Visibility{true});
  GUI::edit(page, ::FIELD);
  GUI::set(page, ::FIELD, GUI::Caret{name.size(), 0});
}

void SOUND::VIEWS::ARRANGEMENT::renaming(GUI::Handle page) {
  if (!GUI::GET::visibility(page, ::FIELD)) return;
  if (GUI::GET::committed(page, ::FIELD)) return ::taken(page);
  if (std::exchange(::fresh, false)) return;
  if (VIEWS::elsewhere("", ::FIELD)) ::lowered(page);
}
