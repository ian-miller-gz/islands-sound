// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <iterator>

#include <island/gui/nga.hpp>

#include "../../kind.hpp"
#include "../../text.hpp"
#include "../views.controls.hpp"
#include "../views.menu.marked.hpp"
#include "piano.internal.hpp"
#include "piano.notation.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;

constexpr STRING::Hot DOOR = "piano.bench.notation";
constexpr STRING::Hot WHOSE = "piano.notation";
constexpr STRING::Hot FORCE = "piano.bench.key";
constexpr STRING::Hot LINE = "bench notation {} map {}";
constexpr STRING::Hot APART = " ";
constexpr Whole COUNT = std::size(ROLL::SHOWN::DRAWINGS);

VIEWS::Sided<Whole> pinned = {{NONE, NONE}};

auto row() -> Whole {
  const Whole drawing = ROLL::GET::drawing();
  if (drawing < ::COUNT) return drawing;
  return ROLL::find(ROLL::GET::notation(), ROLL::PRESENTATION::GRID);
}

void raise() {
  Vector<String> rows;
  Vector<Flag> ticks;
  for (Whole row = 0; row < ::COUNT; ++row) {
    rows.push_back(TEXT::get(ROLL::SHOWN::DRAWINGS[row]));
    ticks.push_back(row == ::row());
  }
  VIEWS::MENU::raise(rows, ::WHOSE, ::DOOR, ticks);
  VIEWS::MENU::tips(VIEWS::TOOLTIPS::filled(ROLL::SHOWN::DRAWINGS));
}

void shown(GUI::Handle page, Whole notation) {
  const Flag tonal = notation == ROLL::TONAL;
  GUI::set(page, ::FORCE, GUI::Visibility{tonal && !ROLL::MODE::editing()});
  GUI::set(page, ROLL::MAP, GUI::Visibility{!tonal});
}

auto joined(const Vector<String> &names) -> String {
  String said;
  for (const String &name : names) said += (said.empty() ? "" : ::APART) + name;
  return said.empty() ? String(ROLL::ABSENT) : said;
}

auto hosted() -> const VIEWS::View * {
  for (const VIEWS::View &unit : VIEWS::roster())
    if (&VIEWS::GET::face(unit) == &ROLL::face()) return &unit;
  return nullptr;
}

void settle(Whole drawing) {
  const VIEWS::View *unit = ::hosted();
  const GUI::NGA::Zoom zoom =
    GUI::NGA::GET::zoom(VIEWS::document(), ROLL::board().c_str());
  const Flag even = !ROLL::GET::staffed() || zoom.value == zoom.down;
  if ((drawing == ::pinned() && even) || unit == nullptr) return;
  if (VIEWS::zoom(*unit, zoom.value, zoom.down)) ::pinned() = drawing;
}

}  // namespace

auto SOUND::VIEWS::ROLL::faced() -> LANE::Face & {
  return LANE::faced(LANE::edited(KIND::NOTES));
}

auto SOUND::VIEWS::ROLL::seen() -> const LANE::Face & {
  return LANE::seen(LANE::edited(KIND::NOTES));
}

void SOUND::VIEWS::ROLL::notate() {
  const Whole row = MENU::taken(::WHOSE);
  if (row < ::COUNT) swapped(row);
  const Whole notation = GET::notation();
  ::settle(GET::drawing());
  map();
  if (!TOOLS::serves()) return;
  const GUI::Handle page = TOOLS::page();
  if (GUI::GET::clicked(page, ::DOOR)) ::raise();
  GUI::set(page, ::DOOR, GUI::Text{TEXT::get(SHOWN::DRAWINGS[::row()])});
  ::shown(page, notation);
}

void SOUND::VIEWS::ROLL::notate(SHELL::Session &session) {
  session.print(
    std::format(::LINE, NOTATIONS[GET::notation()], ::joined(GET::mapped())));
  present(session);
}
