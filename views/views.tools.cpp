// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <span>

#include "views.controls.hpp"
#include "views.tools.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::SPLIT::BELOW;
using VIEWS::SPLIT::UPPER;

constexpr STRING::Hot SET = "{}.tools";
constexpr STRING::Hot ARRANGER[] = {
  "arranger.session", "arranger.lane", "arranger.rule", "arrangement.tools",
  "lane.tools"};
constexpr STRING::Hot GRAPH[] = {"graph.palette"};

struct Row {
  STRING::Hot view = "", face = "", set = "";
  std::span<const STRING::Hot> worn;
};

constexpr Row ROWS[] = {
  {"arranger", "arrangement", "arrangement.tools", ::ARRANGER},
  {"arranger", "piano", "piano.tools", ::ARRANGER},
  {"arranger", "signals", "signals.tools", ::ARRANGER},
  {"arranger", "wave", "wave.tools", ::ARRANGER},
  {"graph", "graph", "graph.palette", ::GRAPH}};

struct Shown {
  const Row *row = nullptr;
  Whole born = 0;
  Flag known = false;
};

VIEWS::WINDOWS::Each<Shown> shown;

auto chosen() -> const Row * {
  const VIEWS::View *unit = VIEWS::SPLIT::aimed();
  if (unit == nullptr) return nullptr;
  const VIEWS::SPLIT::Turn turn(VIEWS::SPLIT::focused() == BELOW);
  const String face = VIEWS::GET::face(*unit).name;
  for (const Row &row : ::ROWS)
    if (unit->name == String(row.view) && face == row.face) return &row;
  return nullptr;
}

auto wears(const Row *row, STRING::Hot id) -> Flag {
  if (row == nullptr) return false;
  for (STRING::Hot worn : row->worn)
    if (String(worn) == id) return true;
  return false;
}

void turn(GUI::Handle page, const Row *row) {
  GUI::set(
    page, VIEWS::TOOLS::PALETTE,
    GUI::Visibility{row != nullptr && !VIEWS::TOOLS::GET::folded()});
  for (const Row &each : ::ROWS)
    for (STRING::Hot id : each.worn)
      GUI::set(page, id, GUI::Visibility{::wears(row, id)});
}

auto full(GUI::Handle page) -> Float {
  const Row *row = ::shown().row;
  return row == nullptr ? 0.0f : GUI::GET::extent(page, row->set).h;
}

}  // namespace

auto SOUND::VIEWS::TOOLS::page() -> GUI::Handle { return SPLIT::home(); }

auto SOUND::VIEWS::TOOLS::serves() -> Flag {
  return SPLIT::focused() == (beneath() ? BELOW : UPPER);
}

auto SOUND::VIEWS::TOOLS::set() -> STRING::Hot {
  const ::Row *row = ::chosen();
  return row == nullptr ? BARE : row->face;
}

void SOUND::VIEWS::TOOLS::lay(GUI::Handle page) {
  ::Shown &held = ::shown();
  const ::Row *row = ::chosen();
  if (reborn(held.born) || !held.known || row != held.row) ::turn(page, row);
  held = {row, held.born, true};
  if (row != nullptr) widen(page, GUI::GET::extent(page, row->set).w);
}

auto SOUND::VIEWS::TOOLS::deep(GUI::Handle page) -> Float {
  return GET::folded() ? 0.0f : ::full(page);
}

void SOUND::VIEWS::TOOLS::show(STRING::Hot stem, Flag on) {
  const String set = std::format(::SET, stem);
  GUI::set(page(), set.c_str(), GUI::Visibility{on});
}
