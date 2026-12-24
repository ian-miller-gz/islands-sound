// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../score.hpp"
#include "../../text.hpp"
#include "../../transport.hpp"
#include "../views.changes.hpp"
#include "piano.doors.hpp"
#include "piano.internal.hpp"
#include "piano.keys.hpp"
#include "piano.notation.hpp"

namespace {
using namespace SOUND;
namespace CHANGES = SOUND::VIEWS::CHANGES;

constexpr STRING::Hot TONICS = "piano.tonic", SCALES = "piano.scale";
constexpr STRING::Hot RESTING = "menu.scale.off";
constexpr STRING::Hot TONE = "menu.tonic.hint", GAMUT = "menu.scale.hint";
constexpr STRING::Hot FIRST = "major", FORCE = "piano.bench.key",
                      NONESUCH = "piano.bench.key.none";

auto standing(const Key &key) -> Flag {
  return SCORE::degree(key, key.tonic) != NONE;
}

auto worded(const Key &key) -> String {
  return ::standing(key) ? SCORE::named(key) : TEXT::get(::NONESUCH);
}

auto gamut(const Key &held) -> String {
  return ::standing(held) ? held.scale : String(::FIRST);
}

auto section() -> Key { return TRANSPORT::keyed(VIEWS::ROLL::marked()); }

void raise(
  STRING::Hot door, STRING::Hot whose, const Vector<String> &rows,
  const Vector<String> &lines) {
  VIEWS::MENU::raise(rows, whose, door);
  VIEWS::MENU::tips(lines);
}

auto tonics(const Key &held) -> Vector<String> {
  Vector<String> rows;
  for (Whole tonic = 0; tonic < CLASSES; ++tonic)
    rows.push_back(SCORE::classed({held.at, tonic, ::gamut(held)}, tonic));
  return rows;
}

void tonics(GUI::Handle page) {
  const Whole row = VIEWS::MENU::taken(::TONICS);
  if (row != NONE && row < CLASSES) {
    const Key held = ::section();
    CHANGES::written({held.at, row, ::gamut(held)});
  }
  if (!GUI::GET::clicked(page, VIEWS::ROLL::TONIC)) return;
  ::raise(
    VIEWS::ROLL::TONIC, ::TONICS, ::tonics(::section()), {TEXT::get(::TONE)});
}

void scales(GUI::Handle page) {
  const Vector<STRING::Hot> names = SCORE::scales();
  const Whole row = VIEWS::MENU::taken(::SCALES);
  if (row != NONE && row <= names.size()) {
    const Key held = ::section();
    CHANGES::written(
      {held.at, held.tonic,
       row < names.size() ? String(names[row]) : String()});
  }
  if (!GUI::GET::clicked(page, VIEWS::ROLL::SCALE)) return;
  Vector<String> rows;
  for (STRING::Hot name : names) rows.push_back(String(name));
  rows.push_back(TEXT::get(::RESTING));
  Vector<String> lines(names.size(), TEXT::get(::GAMUT));
  lines.push_back(VIEWS::TOOLTIPS::filled(::RESTING));
  ::raise(VIEWS::ROLL::SCALE, ::SCALES, rows, lines);
}

}  // namespace

void SOUND::VIEWS::ROLL::doors() {
  notate();
  if (!TOOLS::serves()) return;
  const GUI::Handle page = TOOLS::page();
  ::tonics(page);
  ::scales(page);
  const Key held = ::section();
  GUI::set(
    page, VIEWS::ROLL::TONIC, GUI::Text{SCORE::classed(held, held.tonic)});
  GUI::set(
    page, VIEWS::ROLL::SCALE,
    GUI::Text{::standing(held) ? held.scale : TEXT::get(::RESTING)});
  GUI::set(page, ::FORCE, GUI::Text{::worded(held)});
}
