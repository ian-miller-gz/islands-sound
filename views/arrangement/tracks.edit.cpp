// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <utility>

#include "../../commands.hpp"
#include "../../history.hpp"
#include "../../timeline.hpp"
#include "../views.keys.hpp"
#include "tracks.internal.hpp"

namespace {
using namespace SOUND;
namespace TRACKS = SOUND::VIEWS::TRACKS;

constexpr STRING::Hot MODE = "tracks.edit.mode", ACCEPT = "tracks.edit.accept";
constexpr STRING::Hot CANCEL = "tracks.edit.cancel";
constexpr STRING::Hot TRACKED = "menu.mode.track", BUSSED = "menu.mode.bus";
constexpr STRING::Hot MODES[] = {::TRACKED, ::BUSSED};
constexpr Whole BUS = 1, UNDO = 'Z';

Whole about = NONE, colour = NONE;
String root, raised;
Flag bussed = false;
Flag fresh = false;

auto held() -> const ARRANGEMENT::Track * {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  if (::about >= tracks.size() || tracks[::about].root != ::root)
    return nullptr;
  return &tracks[::about];
}

void closed(GUI::Handle page) {
  TRACKS::lowered(page);
  ::about = NONE;
}

void dismissed(GUI::Handle page) {
  const Flag made = TRACKS::making();
  ::closed(page);
  if (made) COMMANDS::undo();
}

void accepted(GUI::Handle page) {
  const ARRANGEMENT::Track *track = ::held();
  if (track == nullptr) return ::closed(page);
  const String name = GUI::GET::text(page, TRACKS::FIELD);
  const Flag bus = track->bus;
  const Whole worn = track->colour;
  HISTORY::begin();
  if (!name.empty() && name != track->name)
    COMMANDS::named(::about, NONE, TRACKS::unique(name, ::about));
  if (::bussed != bus) COMMANDS::bussed(::about, ::bussed);
  if (::colour != worn) COMMANDS::coloured(::about, ::colour);
  HISTORY::end();
  ::closed(page);
}

auto undone(GUI::Handle page) -> Flag {
  const INPUT::KEYS::Event chord = GUI::GET::passed(page);
  if (
    !chord.control || chord.shift || VIEWS::folded(chord.codepoint) != ::UNDO ||
    String(GUI::GET::text(page, TRACKS::FIELD)) != ::raised)
    return false;
  ::closed(page);
  COMMANDS::undo();
  return true;
}

auto chosen(GUI::Handle page) -> Flag {
  const Whole row = VIEWS::MENU::taken(TRACKS::SHEET);
  if (row != NONE) ::bussed = row == ::BUS;
  if (GUI::GET::clicked(page, ::MODE)) {
    VIEWS::MENU::raise(
      {TEXT::get(::TRACKED), TEXT::get(::BUSSED)}, TRACKS::SHEET, ::MODE);
    VIEWS::MENU::tips(VIEWS::TOOLTIPS::filled(::MODES));
    VIEWS::MENU::veil(false);
  }
  GUI::set(page, ::MODE, GUI::Text{TEXT::get(::bussed ? ::BUSSED : ::TRACKED)});
  return row != NONE;
}

}  // namespace

void SOUND::VIEWS::TRACKS::edit(Whole track) {
  const GUI::Handle page = document();
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  ::about = track;
  ::root = track < tracks.size() ? tracks[track].root : String();
  const ARRANGEMENT::Track *held = ::held();
  if (held == nullptr) return ::closed(page);
  settled(::root);
  ::raised = held->name;
  GUI::set(page, FIELD, GUI::Text{held->name});
  ::bussed = held->bus;
  ::colour = held->colour;
  raised(page);
  mark(::colour);
  GUI::edit(page, FIELD);
  GUI::set(page, FIELD, GUI::Caret{held->name.size(), 0});
  ::fresh = true;
}

void SOUND::VIEWS::TRACKS::editing() {
  const GUI::Handle page = document();
  if (!GUI::GET::visibility(page, SHEET)) return;
  if (::held() == nullptr) return ::closed(page);
  if (::undone(page)) return;
  const Whole cell = swatched();
  if (cell != NONE) ::colour = cell;
  mark(::colour);
  if (::chosen(page)) return;
  if (GUI::GET::committed(page, FIELD)) return ::accepted(page);
  if (GUI::GET::clicked(page, ::ACCEPT)) return ::accepted(page);
  if (GUI::GET::clicked(page, ::CANCEL)) return ::dismissed(page);
  if (VIEWS::MENU::standing() || std::exchange(::fresh, false)) return;
  if (VIEWS::escaped()) return ::dismissed(page);
  if (VIEWS::elsewhere(ROWS, SHEET)) ::accepted(page);
}

void SOUND::VIEWS::TRACKS::editing(SHELL::Session &session) {
  const GUI::Handle page = document();
  if (!GUI::GET::visibility(page, SHEET)) return session.print("edit down");
  session.print(
    std::format(
      "edit track {} name {} {} colour {}", ::about,
      String(GUI::GET::text(page, FIELD)), ::bussed ? "bus" : "track",
      ::colour));
}
