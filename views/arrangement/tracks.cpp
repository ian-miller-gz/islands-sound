// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../commands.hpp"
#include "../../timeline.hpp"
#include "../views.letters.hpp"
#include "../views.swatch.hpp"
#include "tracks.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot NAMED = "name";
constexpr STRING::Hot EDIT = "edit";
constexpr STRING::Hot SHED = "shed";
constexpr STRING::Hot CHIP = "chip";

VIEWS::Lasting<Vector<Whole>> chips;
Whole counted = 0;

void named(GUI::Handle page, const String &cell, Whole track) {
  VIEWS::LETTERS::fit(page, cell.c_str(), TIMELINE::held().tracks[track].name);
}

void chipped(GUI::Handle page, const String &cell, Whole row, Whole track) {
  const Whole colour = TIMELINE::held().tracks[track].colour;
  if (row >= ::chips().size()) ::chips().resize(row + 1, NONE);
  if (::chips()[row] == colour) return;
  ::chips()[row] = colour;
  GUI::set(
    page, (cell + "." + ::CHIP).c_str(),
    GUI::Style{VIEWS::swatch(colour).c_str()});
}

auto acted(GUI::Handle page, const String &cell, Whole track) -> Flag {
  if (GUI::GET::clicked(page, (cell + "." + ::EDIT).c_str())) {
    VIEWS::TRACKS::edit(track);
    return false;
  }
  const String shed = cell + "." + ::SHED;
  GUI::set(page, shed.c_str(), GUI::Visibility{!VIEWS::TRACKS::master(track)});
  if (!GUI::GET::clicked(page, shed.c_str())) return false;
  VIEWS::TRACKS::lowered(page);
  VIEWS::TRACKS::shed(track);
  return true;
}

void run() {
  const GUI::Handle page = VIEWS::document();
  VIEWS::TRACKS::made(page);
  VIEWS::TRACKS::editing();
  VIEWS::TRACKS::ordering(page);
  VIEWS::TRACKS::menu(page);
  if (GUI::GET::activated(page, VIEWS::TRACKS::ROWS))
    VIEWS::TRACKS::edit(GUI::GET::cursor(page, VIEWS::TRACKS::ROWS));
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  GUI::set(page, VIEWS::TRACKS::ROWS, GUI::Rows{tracks.size()});
  if (::chips.renewed() || tracks.size() != ::counted) ::chips().clear();
  ::counted = tracks.size();
  VIEWS::TRACKS::steadied(page);
  const Whole first = GUI::GET::first(page, VIEWS::TRACKS::ROWS);
  for (Whole row = 0; first + row < tracks.size(); ++row) {
    const String cell = std::format("{}.{}", VIEWS::TRACKS::ROWS, row);
    if (!GUI::GET::visibility(page, cell.c_str())) break;
    if (::acted(page, cell, first + row)) return;
    VIEWS::TRACKS::hush(
      page, {cell + ".mute", cell + ".solo"}, first + row, NONE);
    GUI::set(
      page, (cell + ".solo").c_str(),
      GUI::Visibility{!VIEWS::TRACKS::master(first + row)});
    ::named(page, cell + "." + ::NAMED, first + row);
    ::chipped(page, cell, row, first + row);
  }
}

void state(SHELL::Session &session) {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  session.print(
    std::format(
      "tracks rows {} cursor {} split {:g}{}", tracks.size(),
      GUI::GET::cursor(VIEWS::document(), VIEWS::TRACKS::ROWS), VIEWS::split(),
      VIEWS::TRACKS::ordering()));
  for (Whole row = 0; row < tracks.size(); ++row)
    session.print(
      std::format(
        "row {} {} lanes {}{}{}", row, tracks[row].name,
        tracks[row].lanes.size(), tracks[row].bus ? " bus" : "",
        COMMANDS::hushed(row, NONE)));
  VIEWS::TRACKS::editing(session);
}

[[maybe_unused]] const Flag offered = VIEWS::offer(
  {.name = VIEWS::TRACKS::NAME, .panel = true, .run = ::run, .state = ::state});

}  // namespace
