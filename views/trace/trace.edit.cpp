// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <utility>

#include "../../graph.hpp"
#include "../../text.hpp"
#include "../../timeline.hpp"
#include "../views.automate.hpp"
#include "trace.edit.hpp"

namespace {
using namespace SOUND;
namespace EDIT = SOUND::VIEWS::TRACE::EDIT;

constexpr STRING::Hot BODY = "trace.body";
constexpr Float PAD = 10.0f;
constexpr STRING::Hot ACCEPT = "trace.edit.accept";
constexpr STRING::Hot CANCEL = "trace.edit.cancel";

}  // namespace

auto SOUND::VIEWS::TRACE::EDIT::sheet() -> Sheet & {
  static Sheet held;
  return held;
}

auto SOUND::VIEWS::TRACE::EDIT::standing(GUI::Handle page) -> Flag {
  return GUI::GET::visibility(page, PANEL);
}

auto SOUND::VIEWS::TRACE::EDIT::held() -> const ARRANGEMENT::TRACK::Lane * {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (sheet().track >= tracks.size()) return nullptr;
  const Vector<ARRANGEMENT::TRACK::Lane> &lanes = tracks[sheet().track].lanes;
  return sheet().lane < lanes.size() ? &lanes[sheet().lane] : nullptr;
}

auto SOUND::VIEWS::TRACE::EDIT::admits() -> Flag {
  const String root = TIMELINE::held().tracks[sheet().track].root;
  return GRAPH::rooted(root) && GRAPH::admitted(root, sheet().lane) != NONE;
}

void SOUND::VIEWS::TRACE::edit(Whole track, Whole lane) {
  const GUI::Handle page = document();
  EDIT::sheet() = {.track = track, .lane = lane};
  const ARRANGEMENT::TRACK::Lane *held = EDIT::held();
  if (held == nullptr) return EDIT::lowered(page);
  const String called = AUTOMATE::titled(track, lane);
  GUI::set(page, EDIT::NAMED, GUI::Text{called});
  EDIT::sheet().called = called;
  EDIT::sheet().kind = held->kind;
  EDIT::sheet().admitting = EDIT::admits();
  EDIT::sheet().channel = held->channel;
  EDIT::laid(page);
  EDIT::forced(page);
  GUI::set(page, EDIT::NOTE, GUI::Text{""});
  if (!EDIT::standing(page))
    VIEWS::room(
      0.0f, GUI::GET::position(page, ::BODY).y +
              GUI::GET::position(page, EDIT::NOTE).y +
              GUI::GET::extent(page, EDIT::NOTE).h + ::PAD);
  GUI::set(page, EDIT::PANEL, GUI::Visibility{true});
  GUI::edit(page, EDIT::NAMED);
  GUI::set(page, EDIT::NAMED, GUI::Caret{called.size(), 0});
  EDIT::sheet().fresh = true;
}

void SOUND::VIEWS::TRACE::editing() {
  const GUI::Handle page = document();
  if (!EDIT::standing(page)) return;
  if (EDIT::held() == nullptr) return EDIT::lowered(page);
  const Flag routed = TRACE::routing(page);
  if (EDIT::worded(page) || routed) return;
  if (GUI::GET::committed(page, EDIT::NAMED)) return EDIT::accepted(page);
  if (GUI::GET::clicked(page, ::ACCEPT)) return EDIT::accepted(page);
  if (GUI::GET::clicked(page, ::CANCEL)) return EDIT::lowered(page);
  if (VIEWS::MENU::standing() || std::exchange(EDIT::sheet().fresh, false))
    return;
  if (VIEWS::escaped()) return EDIT::lowered(page);
  if (VIEWS::elsewhere(LANES, EDIT::PANEL)) EDIT::accepted(page);
}

void SOUND::VIEWS::TRACE::editing(SHELL::Session &session) {
  const GUI::Handle page = document();
  if (!EDIT::standing(page)) return session.print("edit down");
  const EDIT::Sheet &held = EDIT::sheet();
  session.print(
    std::format(
      "edit track {} lane {} name {} kind {} {}", held.track, held.lane,
      String(GUI::GET::text(page, EDIT::NAMED)), KIND::spoken(held.kind),
      TEXT::get(held.admitting ? EDIT::ADMITS : EDIT::SHUT)));
}
