// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../timeline.hpp"
#include "../views.swatch.hpp"
#include "tracks.internal.hpp"

namespace {
using namespace SOUND;
namespace COLOUR = SOUND::ARRANGEMENT::TRACK::COLOUR;

constexpr STRING::Hot GRID = "tracks.edit.swatches";
constexpr STRING::Hot CELLED = "button";
constexpr STRING::Hot INKED = "panel";
constexpr STRING::Hot INK = "ink";
constexpr STRING::Hot PLAIN = "swatch";
constexpr STRING::Hot MARK = "swatchmark";
constexpr Float PITCH = 24.0f;
constexpr Float CELL = 22.0f;
constexpr Float INSET = 4.0f;
constexpr Float SQUARE = CELL - INSET - INSET;

Whole born = 0;
Whole worn = NONE;

auto cell(Whole n) -> String { return std::format("{}.{}", ::GRID, n); }

void inked(GUI::Handle page, const String &parent, Whole n) {
  const String id = parent + "." + ::INK;
  GUI::NODES::create(page, parent.c_str(), ::INKED, id.c_str());
  GUI::set(page, id.c_str(), GUI::Style{VIEWS::swatch(n).c_str()});
  GUI::set(page, id.c_str(), GUI::Position{::INSET, ::INSET});
  GUI::set(page, id.c_str(), GUI::Extent{::SQUARE, ::SQUARE});
}

void composed(GUI::Handle page, Whole n) {
  const String id = ::cell(n);
  const Float across = Float(n / COLOUR::TONES) * ::PITCH;
  const Float down = Float(n % COLOUR::TONES) * ::PITCH;
  GUI::NODES::create(page, ::GRID, ::CELLED, id.c_str());
  GUI::set(page, id.c_str(), GUI::Style{::PLAIN});
  GUI::set(page, id.c_str(), GUI::Position{across, down});
  GUI::set(page, id.c_str(), GUI::Extent{::CELL, ::CELL});
  VIEWS::TOOLTIPS::note(page, id, ::GRID);
  ::inked(page, id, n);
}

void composed(GUI::Handle page) {
  const Whole now = GUI::GET::generation(page);
  if (now == ::born) return;
  ::born = now;
  ::worn = NONE;
  for (Whole n = 0; n < COLOUR::COUNT; ++n) ::composed(page, n);
}

void dressed(GUI::Handle page, Whole n, STRING::Hot style) {
  if (n < COLOUR::COUNT) GUI::set(page, ::cell(n).c_str(), GUI::Style{style});
}

}  // namespace

auto SOUND::VIEWS::TRACKS::swatched() -> Whole {
  const GUI::Handle page = document();
  if (::born != GUI::GET::generation(page)) return NONE;
  for (Whole n = 0; n < COLOUR::COUNT; ++n)
    if (GUI::GET::clicked(page, ::cell(n).c_str())) return n;
  return NONE;
}

void SOUND::VIEWS::TRACKS::mark(Whole held) {
  const GUI::Handle page = document();
  ::composed(page);
  if (held == ::worn) return;
  ::dressed(page, ::worn, ::PLAIN);
  ::dressed(page, held, ::MARK);
  ::worn = held;
}
