// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "graph.door.quick.hpp"
#include "graph.keys.hpp"
#include "graph.replace.hpp"
#include "graph.panel.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot PLUS = "graph.plus";
constexpr STRING::Hot CATALOG = "graph.catalog";
constexpr STRING::Hot PALETTE = "graph.palette";
constexpr Float AIR = 6.0f;
constexpr STRING::Hot ROWS = "graph.catalog.rows";
constexpr Float WIDE = 232.0f;
constexpr Float FRAME = 12.0f;
constexpr STRING::Hot NAMED = ".name";
constexpr STRING::Hot KIND = ".kind";

void written(
  GUI::Handle page, const String &cell, const String &name,
  const String &kind) {
  VIEWS::LETTERS::fit(page, (cell + ::NAMED).c_str(), name);
  VIEWS::LETTERS::fit(page, (cell + ::KIND).c_str(), kind);
}

void offered(GUI::Handle page, const VIEWS::WIRED::QUICK::Rows &rows) {
  const Float step =
    GUI::GET::pitch(page, ::ROWS) + GUI::GET::pad(page, ::ROWS);
  const VIEWS::Hang hang = VIEWS::hung(
    page, ::PALETTE, ::FRAME + Float(rows.names.size()) * step, ::AIR);
  GUI::set(page, ::CATALOG, GUI::Extent{::WIDE, hang.deep});
  GUI::set(page, ::ROWS, GUI::Rows{rows.names.size()});
  const Whole first = GUI::GET::first(page, ::ROWS);
  for (Whole row = 0; first + row < rows.names.size(); ++row) {
    const String cell = std::format("{}.{}", ::ROWS, row);
    if (!GUI::GET::visibility(page, cell.c_str())) break;
    ::written(page, cell, rows.names[first + row], rows.kinds[first + row]);
  }
}

void took(GUI::Handle page, const Vector<String> &rows) {
  const Whole row = GUI::GET::cursor(page, ::ROWS);
  if (row >= rows.size()) return;
  VIEWS::WIRED::BROWSE::quick(false);
  if (row + 1 == rows.size()) return VIEWS::WIRED::raise(true);
  VIEWS::WIRED::take(rows[row], ::ROWS, row);
}

}  // namespace

void SOUND::VIEWS::WIRED::door() {
  if (!TOOLS::serves() || browsing()) return;
  const GUI::Handle page = TOOLS::page();
  const VIEWS::WIRED::QUICK::Rows rows = VIEWS::WIRED::QUICK::rows();
  ::offered(page, rows);
  if (GUI::GET::clicked(page, ::PLUS)) return BROWSE::quick(!BROWSE::quicked());
  if (!BROWSE::quicked()) return;
  if (GUI::GET::activated(page, ::ROWS)) return ::took(page, rows.names);
  if (VIEWS::elsewhere(::PLUS, ::CATALOG)) BROWSE::quick(false);
}

void SOUND::VIEWS::WIRED::BROWSE::quick(Flag on) {
  if (on) VIEWS::TOOLS::fold(false);
  if (on) GUI::set(VIEWS::TOOLS::page(), ::ROWS, GUI::Cursor{0});
  GUI::set(VIEWS::TOOLS::page(), ::CATALOG, GUI::Visibility{on});
}

auto SOUND::VIEWS::WIRED::BROWSE::quicked() -> Flag {
  return GUI::GET::visibility(VIEWS::TOOLS::page(), ::CATALOG);
}
