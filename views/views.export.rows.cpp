// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <utility>

#include "../graph.hpp"
#include "../text.hpp"
#include "../timeline.hpp"
#include "views.export.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot ASK = "export.ask";
constexpr STRING::Hot ROWS = "export.rows";
constexpr STRING::Hot TICK = "tick";
constexpr STRING::Hot NAMED = "name";
constexpr STRING::Hot CHOSEN = "✓";
constexpr STRING::Hot LIT = "exportchosen";
constexpr STRING::Hot PLAIN = "ink";
constexpr STRING::Hot BUSSED = "export.rows.bussed";
constexpr STRING::Hot APART = " ";
constexpr Float HEAD = 32.0f;
constexpr Float FOOT = 218.0f;
constexpr Whole LISTED = 10;

Vector<Flag> chosen;
Whole marked = NONE;

auto step(GUI::Handle page) -> Float {
  return GUI::GET::pitch(page, ::ROWS) + GUI::GET::pad(page, ::ROWS);
}

void rowed(GUI::Handle page, const String &cell, Whole track) {
  const ARRANGEMENT::Track &row = TIMELINE::held().tracks[track];
  const Flag ticked = ::chosen[track];
  const Flag lit = ticked && track != GUI::GET::cursor(page, ::ROWS);
  const String tick = cell + "." + ::TICK, name = cell + "." + ::NAMED;
  GUI::set(page, tick.c_str(), GUI::Text{ticked ? String(::CHOSEN) : String()});
  GUI::set(
    page, name.c_str(),
    GUI::Text{row.name + (row.bus ? ::APART + TEXT::get(::BUSSED) : String())});
  GUI::set(page, tick.c_str(), GUI::Style{lit ? ::LIT : ::PLAIN});
  GUI::set(page, name.c_str(), GUI::Style{lit ? ::LIT : ::PLAIN});
}

}  // namespace

auto SOUND::VIEWS::EXPORT::chosen() -> const Vector<Flag> & { return ::chosen; }

void SOUND::VIEWS::EXPORT::listed(GUI::Handle page) {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  ::chosen.resize(tracks.size(), false);
  GUI::set(page, ::ROWS, GUI::Rows{tracks.size()});
  const GUI::Extent size = GUI::GET::extent(page, ::ASK);
  const auto shown = Float(std::min(tracks.size(), ::LISTED));
  GUI::set(
    page, ::ASK, GUI::Extent{size.w, ::HEAD + shown * ::step(page) + ::FOOT});
  if (::marked != NONE && GUI::GET::window(page, ::ROWS) != 0)
    GUI::set(page, ::ROWS, GUI::Cursor{std::exchange(::marked, NONE)});
  const Whole first = GUI::GET::first(page, ::ROWS);
  for (Whole row = 0; first + row < tracks.size(); ++row) {
    const String cell = std::format("{}.{}", ::ROWS, row);
    if (!GUI::GET::visibility(page, cell.c_str())) break;
    ::rowed(page, cell, first + row);
  }
}

void SOUND::VIEWS::EXPORT::opened(GUI::Handle page) {
  ::chosen.clear();
  ::marked = NONE;
  listed(page);
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  const String master = GRAPH::claimed(GRAPH::clock());
  for (Whole track = 0; track < tracks.size(); ++track) {
    if (master.empty() || tracks[track].root != master) continue;
    ::chosen[track] = true;
    ::marked = track;
  }
}

auto SOUND::VIEWS::EXPORT::toggled(GUI::Handle page) -> Flag {
  if (!GUI::GET::activated(page, ::ROWS)) return false;
  const Whole row = GUI::GET::cursor(page, ::ROWS);
  if (row < ::chosen.size()) ::chosen[row] = !::chosen[row];
  return true;
}
