// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>

#include "../../kind.hpp"
#include "../../text.hpp"
#include "../arranger/arranger.face.hpp"
#include "../lane/lane.mark.hpp"
#include "../views.letters.hpp"
#include "../views.split.regions.hpp"
#include "trace.internal.hpp"

namespace {
using namespace SOUND;
namespace TRACE = SOUND::VIEWS::TRACE;
namespace LANE = SOUND::VIEWS::LANE;

constexpr STRING::Hot NAMED = "name";
constexpr STRING::Hot KINDED = "kind";
constexpr STRING::Hot PLACED = "at";
constexpr STRING::Hot TINTED = "tint";
constexpr STRING::Hot PLATE = "plate";
constexpr STRING::Hot MARK = "selected";
constexpr STRING::Hot SPAN = "{} · {}";
constexpr STRING::Hot PATTERN = "cliprow";
constexpr STRING::Hot BRIEF = "Audio";
constexpr Float AIR = 8.0f, SPARE = 1.0f, LEAST = 48.0f;
constexpr Float BAR = 1.0f, TENTHS = 10.0f, HUNDREDTHS = 100.0f;

struct Columns {
  Float kind = 0.0f, at = 0.0f;
};

Whole pending = NONE;

void pressed(const TRACE::Clipped &row) {
  if (row.scoped) {
    const VIEWS::SPLIT::Turn turn(VIEWS::SPLIT::turned());
    LANE::scope(NONE);
    return;
  }
  const Whole track = TRACE::attended();
  if (track == NONE || !VIEWS::ARRANGER::edit(track, row.lane)) return;
  ::pending = row.clip;
}

auto part(const String &stem, STRING::Hot name) -> String {
  return stem + "." + name;
}

auto kinded(const TRACE::Clipped &row) -> String {
  return TEXT::get(KIND::shown(row.kind));
}

auto spanned(const TRACE::Clipped &row) -> String {
  const Float grain = row.bars < ::BAR ? ::HUNDREDTHS : ::TENTHS;
  return std::format(::SPAN, row.place, std::round(row.bars * grain) / grain);
}

auto wide(GUI::Handle page, STRING::Hot name, const String &text) -> Float {
  const Float letter = GUI::GET::size(page, ::part(::PATTERN, name).c_str());
  return Float(UNICODE::columns(text)) * VIEWS::LETTERS::ADVANCE * letter +
         ::SPARE;
}

auto columned(GUI::Handle page, const Vector<TRACE::Clipped> &rows) -> Columns {
  Columns columns;
  const Float most = ::wide(page, ::KINDED, ::BRIEF);
  for (const TRACE::Clipped &row : rows) {
    const Float kind = ::wide(page, ::KINDED, ::kinded(row));
    columns.kind = std::max(columns.kind, std::min(kind, most));
    columns.at = std::max(columns.at, ::wide(page, ::PLACED, ::spanned(row)));
  }
  return columns;
}

void seated(GUI::Handle page, const String &cell, Columns columns) {
  const String name = ::part(::PATTERN, ::NAMED);
  const String kind = ::part(::PATTERN, ::KINDED);
  const String at = ::part(::PATTERN, ::PLACED);
  const GUI::Position edge = GUI::GET::position(page, at.c_str());
  const Float past = columns.at + ::AIR - edge.x;
  const Float room = GUI::GET::measured(page, cell.c_str()).w -
                     GUI::GET::position(page, name.c_str()).x - past;
  columns.kind = std::clamp(room - ::LEAST - ::AIR, 0.0f, columns.kind);
  GUI::set(
    page, ::part(cell, ::PLACED).c_str(),
    GUI::Extent{columns.at, GUI::GET::extent(page, at.c_str()).h});
  GUI::set(
    page, ::part(cell, ::KINDED).c_str(),
    GUI::Position{-past, GUI::GET::position(page, kind.c_str()).y});
  GUI::set(
    page, ::part(cell, ::KINDED).c_str(),
    GUI::Extent{columns.kind, GUI::GET::extent(page, kind.c_str()).h});
  GUI::set(
    page, ::part(cell, ::NAMED).c_str(),
    GUI::Extent{
      past + columns.kind + ::AIR, GUI::GET::extent(page, name.c_str()).h});
}

auto rowed(GUI::Handle page, const Vector<TRACE::Clipped> &rows) -> Flag {
  Flag moved = false;
  const Whole first = GUI::GET::first(page, TRACE::CLIPS);
  const Columns columns = ::columned(page, rows);
  for (Whole row = 0; first + row < rows.size(); ++row) {
    const String cell = std::format("{}.{}", TRACE::CLIPS, row);
    if (!GUI::GET::visibility(page, cell.c_str())) break;
    const TRACE::Clipped &one = rows[first + row];
    if (GUI::GET::clicked(page, cell.c_str())) {
      ::pressed(one);
      moved = true;
    }
    ::seated(page, cell, columns);
    VIEWS::LETTERS::fit(page, ::part(cell, ::NAMED).c_str(), one.name);
    VIEWS::LETTERS::fit(page, ::part(cell, ::KINDED).c_str(), ::kinded(one));
    VIEWS::LETTERS::fit(page, ::part(cell, ::PLACED).c_str(), ::spanned(one));
    const String plate = ::PLATE + String(KIND::spoken(one.kind));
    GUI::set(page, ::part(cell, ::TINTED).c_str(), GUI::Style{plate.c_str()});
  }
  return moved;
}

void marked(GUI::Handle page, const Vector<TRACE::Clipped> &rows) {
  for (Whole row = 0; row < rows.size(); ++row) {
    if (!rows[row].scoped) continue;
    GUI::set(page, TRACE::CLIPS, GUI::Cursor{row});
    GUI::set(page, TRACE::CLIPS, GUI::Mark{::MARK});
    return;
  }
  GUI::set(page, TRACE::CLIPS, GUI::Mark{});
}

}  // namespace

void SOUND::VIEWS::TRACE::clips() {
  const GUI::Handle page = document();
  if (::pending != NONE) {
    const SPLIT::Turn turn(SPLIT::turned());
    LANE::scope(::pending);
  }
  ::pending = NONE;
  const Vector<Clipped> rows = clipped();
  GUI::set(page, CLIPS, GUI::Rows{rows.size()});
  GUI::set(page, EMPTY, GUI::Visibility{rows.empty()});
  const Flag moved = ::rowed(page, rows);
  ::marked(page, moved ? clipped() : rows);
}
