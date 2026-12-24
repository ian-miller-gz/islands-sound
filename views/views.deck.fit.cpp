// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "views.deck.tempo.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot DECK = "deck";
constexpr STRING::Hot RESTORE = "deck.restore";
constexpr STRING::Hot POSITION = "deck.position";
constexpr Float WEST = 6.0f, EAST = 38.0f;
constexpr Float AIR = 2.0f;
constexpr Float READ = 80.0f, SPARE = 14.0f;

struct Cell {
  STRING::Hot id = "";
  Float room = 0.0f;
  Whole rank = 0;
};

constexpr Cell CELLS[] = {
  {"deck.behind", 30.0f, 2},
  {"deck.play", 30.0f},
  {"deck.stop", 30.0f},
  {"deck.ahead", 30.0f, 3},
  {"deck.record", 30.0f},
  {"deck.loop", 30.0f},
  {"deck.chase", 30.0f},
  {POSITION, READ},
  {"deck.tempo", 88.0f},
  {"deck.tempo.unit", 36.0f, 5},
  {RESTORE, 32.0f},
  {"deck.click", 30.0f, 1},
  {"deck.count", 44.0f, 4},
  {"session.name", 150.0f, 6}};
constexpr Whole ALL = 7;

struct Fit {
  Whole shown = ALL;
  Flag reserved = true;
};

auto is(const Cell &cell, STRING::Hot id) -> Flag {
  return String(cell.id) == id;
}

auto takes(GUI::Handle page, const Cell &cell, const Fit &fit) -> Flag {
  if (::is(cell, ::RESTORE))
    return fit.reserved || GUI::GET::visibility(page, ::RESTORE);
  return cell.rank < fit.shown;
}

auto run(GUI::Handle page, const Fit &fit) -> Float {
  Float wide = ::WEST + ::EAST;
  for (const Cell &cell : ::CELLS)
    if (::takes(page, cell, fit)) wide += cell.room;
  return wide;
}

void seat(GUI::Handle page, STRING::Hot id, Float west) {
  const GUI::Position at = GUI::GET::position(page, id);
  if (at.x != west) GUI::set(page, id, GUI::Position{west, at.y});
}

void widen(GUI::Handle page, Float wide) {
  const GUI::Extent size = GUI::GET::extent(page, ::POSITION);
  if (size.w != wide) GUI::set(page, ::POSITION, GUI::Extent{wide, size.h});
}

void pack(GUI::Handle page, const Fit &fit, Float spare) {
  Float west = ::WEST;
  for (const Cell &cell : ::CELLS) {
    const Flag on = ::takes(page, cell, fit);
    if (!::is(cell, ::RESTORE) && GUI::GET::visibility(page, cell.id) != on)
      GUI::set(page, cell.id, GUI::Visibility{on});
    if (!on) continue;
    ::seat(page, cell.id, west);
    west += cell.room + (::is(cell, ::POSITION) ? spare : 0.0f);
  }
  ::widen(page, ::READ + spare - ::AIR);
}

}  // namespace

void SOUND::VIEWS::DECK::fit(GUI::Handle page) {
  const Float room = GUI::GET::measured(page, ::DECK).w;
  if (room <= 0.0f) return;
  ::Fit fit;
  if (::run(page, fit) + ::SPARE > room) fit.reserved = false;
  while (fit.shown > 1 && ::run(page, fit) > room) --fit.shown;
  ::pack(page, fit, std::clamp(room - ::run(page, fit), 0.0f, ::SPARE));
}
