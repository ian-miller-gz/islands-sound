// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../graph.hpp"
#include "graph.browse.crop.hpp"
#include "graph.browse.favourites.hpp"
#include "graph.keys.hpp"
#include "graph.panel.hpp"
#include "graph.pick.hpp"

namespace {
using namespace SOUND;
namespace BROWSE = SOUND::VIEWS::WIRED::BROWSE;

Map<GUI::Handle, String> filing;

auto said(const BROWSE::Offer &row) -> String {
  if (row.directory)
    return std::format("directory {} holds {}", row.name, row.holds);
  if (!row.reading.empty())
    return std::format(
      "offer {} {} among {}", row.name, row.reading, BROWSE::filed(row));
  return std::format(
    "offer {} takes {} gives {} among {}", row.name, BROWSE::spelled(row.takes),
    BROWSE::spelled(row.gives), BROWSE::filed(row));
}

}  // namespace

void SOUND::VIEWS::WIRED::BROWSE::enter(const String &path) {
  GUI::set(VIEWS::TOOLS::page(), ROWS, GUI::Cursor{0});
  VIEWS::WIRED::raise(path);
}

void SOUND::VIEWS::WIRED::raise(Flag on) {
  const GUI::Handle page = TOOLS::page();
  BROWSE::seat(page, on);
  ::filing[page].clear();
  BROWSE::forget();
  GUI::set(page, BROWSE::PANEL, GUI::Visibility{on});
}

void SOUND::VIEWS::WIRED::raise(const String &filing) {
  const GUI::Handle page = TOOLS::page();
  BROWSE::seat(page, true);
  if (!browsing()) unpick(VIEWS::document());
  ::filing[page] = filing;
  BROWSE::forget();
  GUI::set(page, BROWSE::PANEL, GUI::Visibility{true});
}

auto SOUND::VIEWS::WIRED::browsing() -> Flag {
  return GUI::GET::visibility(TOOLS::page(), BROWSE::PANEL);
}

auto SOUND::VIEWS::WIRED::filed() -> String {
  return browsing() ? ::filing[TOOLS::page()] : String();
}

void SOUND::VIEWS::WIRED::lapse() {
  if (String(TOOLS::set()) == VIEW) return;
  if (browsing()) raise(false);
  if (BROWSE::quicked()) BROWSE::quick(false);
}

void SOUND::VIEWS::WIRED::browse() {
  keys();
  if (!TOOLS::serves()) return lapse();
  const GUI::Handle page = TOOLS::page();
  const String filing = ::filing[page];
  const Vector<BROWSE::Offer> rows = BROWSE::shown(filing);
  listing(page, rows);
  if (!browsing()) return;
  BROWSE::head(page, filing);
  BROWSE::sought(page);
  if (GUI::GET::clicked(page, BROWSE::UP))
    return BROWSE::enter(BROWSE::up(filing));
  const Flag asked = MENU::standing();
  BROWSE::favouring(page, rows);
  if (GUI::GET::activated(page, BROWSE::ROWS)) return BROWSE::took(page, rows);
  if (asked || !VIEWS::elsewhere(DOORS, BROWSE::PANEL)) return;
  raise(false);
}

void SOUND::VIEWS::WIRED::say(SHELL::Session &session) {
  if (!TOOLS::serves() || !browsing()) return;
  const GUI::Handle page = TOOLS::page();
  const String filing = ::filing[page];
  const String run = GUI::GET::text(page, BROWSE::FIND);
  const Vector<BROWSE::Offer> rows = BROWSE::shown(filing);
  session.print(
    std::format(
      "browse rows {} cursor {}{}{}", rows.size(),
      GUI::GET::cursor(page, BROWSE::ROWS),
      filing.empty() ? String() : " filed " + filing,
      run.empty() ? String() : " sought " + run));
  for (const BROWSE::Offer &row : rows) session.print(::said(row));
  BROWSE::tell(session, page);
}
