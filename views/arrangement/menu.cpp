// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>
#include "../../commands.hpp"
#include "../../text.hpp"
#include "../../timeline.hpp"
#include "../levels/levels.hpp"
#include "../views.automate.hpp"
#include "../views.why.hpp"
#include "acts.internal.hpp"
#include "arrangement.internal.hpp"
#include "arrangement.opened.hpp"
#include "bands.internal.hpp"
#include "boxes.internal.hpp"
#include "outtakes.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot WHOSE = "arrangement";
constexpr STRING::Hot TRACKED = "menu.arrangement.track";
constexpr STRING::Hot BUSSED = "menu.arrangement.bus";
constexpr STRING::Hot ROWS[] = {::TRACKED, ::BUSSED, VIEWS::WHY::ROW};
constexpr Whole BUS = 1, WHY = 2;

struct Subject {
  Whole track = NONE, box = NONE;
};
Subject about;

auto driven(GUI::Handle page, const GUI::NGA::Ask &ask, const GUI::Position &at)
  -> Flag {
  using namespace VIEWS::ARRANGEMENT;
  if (ask.x - GUI::GET::origin(page, board().c_str()).x >= GUTTER) return false;
  if (at.y < ribbons()[ribboned(at.y)].top + TITLE) return false;
  const VIEWS::ARRANGEMENT::Row on = row(at.y);
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (on.track >= tracks.size() || on.lane >= tracks[on.track].lanes.size())
    return false;
  if (tracks[on.track].lanes[on.lane].kind != KIND::CONTROL) return false;
  VIEWS::AUTOMATE::pick(on.track, on.lane);
  return true;
}

void took(Whole row) {
  const ::Subject held = ::about;
  ::about = {};
  if (held.box == NONE && row == ::WHY)
    return VIEWS::WHY::raise({.track = held.track});
  if (held.box == NONE) return void(COMMANDS::bussed(held.track, row == ::BUS));
  VIEWS::ARRANGEMENT::BOX::take(held.box, row);
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::aboard(const GUI::Position &at)
  -> GUI::Position {
  const String id = board();
  const GUI::Position corner = GUI::GET::origin(document(), id.c_str());
  const GUI::NGA::Pan pan = GUI::NGA::GET::pan(document(), id.c_str());
  const GUI::NGA::Zoom zoom = GUI::NGA::GET::zoom(document(), id.c_str());
  if (zoom.value <= 0.0f) return at;
  const Float down = zoom.down > 0.0f ? zoom.down : zoom.value;
  return {
    pan.x + (at.x - corner.x) / zoom.value, pan.y + (at.y - corner.y) / down};
}

void SOUND::VIEWS::ARRANGEMENT::menu() {
  const GUI::Handle page = VIEWS::document();
  if (::about.track != NONE) {
    const Whole row = VIEWS::MENU::taken(::WHOSE);
    if (row != NONE) return ::took(row);
    if (!VIEWS::MENU::standing()) ::about = {};
  }
  const GUI::NGA::Ask ask = GUI::NGA::GET::asked(page);
  if (ask.board.empty() || ask.board != board()) return;
  if (LEVELS::offered(page)) return;
  const GUI::Position at = aboard({ask.x, ask.y});
  if (OUTTAKES::asked(at, ask)) return;
  const Whole box = boxed(at.x, at.y);
  if (box != NONE) {
    ::about = {boxes()[box].track, box};
    VIEWS::MENU::raise(
      BOX::labels(box, at.x, TEXT::get), ask.x, ask.y, ::WHOSE);
    return VIEWS::MENU::tips(BOX::labels(box, at.x, TOOLTIPS::filled));
  }
  const Whole track = ribboned(at.y);
  if (track == NONE || ::driven(page, ask, at)) return;
  ::about = {.track = track};
  VIEWS::MENU::raise(
    {TEXT::get(::TRACKED), TEXT::get(::BUSSED), TEXT::get(WHY::ROW)}, ask.x,
    ask.y, ::WHOSE);
  VIEWS::MENU::tips(TOOLTIPS::filled(::ROWS));
}
