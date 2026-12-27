// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include <island/gui/tip.hpp>

#include "../text.hpp"
#include "views.tooltips.hpp"

namespace {
using namespace SOUND;

struct List {
  STRING::Hot list = "", pattern = "";
  Flag lined = true, columned = false;
};

struct Cell {
  String name, line;
};
constexpr Flag LINED = true, BARE = false, COLUMNED = true;
constexpr STRING::Hot COLUMNS[] = {"c1", "c2", "c3"};

constexpr List LISTS[] = {
  {"tracks.rows", "trackrow"},
  {"trace.rows", "tracerow"},
  {"trace.lanes", "lanerow"},
  {"trace.clips", "cliprow"},
  {"trace.edit.to", "torow"},
  {"lane.mapping.rows", "maprow"},
  {"lane.numbers.rows", "numberrow"},
  {"wave.rows", "rig", BARE},
  {"graph.catalog.rows", "quickrow"},
  {"graph.browse.rows", "browserow"},
  {"params.rows", "rig", LINED, COLUMNED},
  {"params.map.rows", "bindrow"},
  {"params.choices.rows", ""},
  {"automate.rows", ""},
  {"export.rows", "exportrow"},
  {"scan.roots", "scanroot", BARE},
  {"scan.rows", "scanrow", BARE},
  {"shelf.rows", "shelfrow"},
  {"files.rows", ""},
  {"settings.outputs", ""},
  {"settings.inputs", ""},
  {"preset.rows", "presetrow"},
  {"sing.rows", ""},
  {"settings.keys", "keyrow", BARE},
  {"split.keys", "", BARE}};

Map<String, Vector<Cell>> known;
Flag again = false;

auto cells(STRING::Hot pattern) -> const Vector<Cell> & {
  if (const auto found = ::known.find(pattern); found != ::known.end())
    return found->second;
  const String head = String(pattern) + ".", tail = GUI::TIP::HINT;
  Vector<Cell> &held = ::known[pattern];
  for (const String &key : TEXT::GET::keys(TEXT::TOOLTIP)) {
    if (!key.starts_with(head) || !key.ends_with(tail)) continue;
    const String stem = key.substr(0, key.size() - tail.size());
    held.push_back({stem.substr(head.size()), VIEWS::TOOLTIPS::filled(stem)});
  }
  return held;
}

void noted(GUI::Handle page, const String &id, const String &line, Flag shown) {
  const Flag held = !GUI::TIP::GET::note(page, id.c_str()).empty();
  if (shown && (!held || ::again) && !line.empty())
    GUI::TIP::note(page, id.c_str(), line);
  if (held && (!shown || (::again && line.empty())))
    GUI::TIP::note(page, id.c_str(), String());
}

void noted(GUI::Handle page, const String &base, const Vector<Cell> &cells) {
  const Flag shown = GUI::GET::visibility(page, base.c_str());
  for (const Cell &cell : cells) {
    const String id = base + "." + cell.name;
    ::noted(
      page, id, cell.line, shown && GUI::GET::visibility(page, id.c_str()));
  }
}

void noted(GUI::Handle page, const List &list) {
  if (!GUI::GET::visibility(page, list.list)) return;
  const String line = list.lined ? VIEWS::TOOLTIPS::filled(list.list) : "";
  const Vector<Cell> &cells = ::cells(list.pattern);
  const Whole first = GUI::GET::first(page, list.list);
  const Whole count = GUI::GET::rows(page, list.list);
  for (Whole row = 0; first + row < count; ++row) {
    const String id = std::format("{}.{}", list.list, row);
    if (!GUI::GET::visibility(page, id.c_str())) break;
    const Flag whole =
      !cells.empty() || GUI::TIP::GET::notes(page, id + ".").empty();
    if (list.lined || !whole) ::noted(page, id, line, whole);
    ::noted(page, id, cells);
    for (STRING::Hot column : ::COLUMNS)
      if (list.columned) ::noted(page, id + "." + column, cells);
  }
}

}  // namespace

void SOUND::VIEWS::TOOLTIPS::rows(GUI::Handle page) {
  if (page == GUI::NONE) return;
  for (const ::List &list : ::LISTS) ::noted(page, list);
}

void SOUND::VIEWS::TOOLTIPS::relay(GUI::Handle page) {
  ::known.clear();
  ::again = true;
  rows(page);
  ::again = false;
  lay(page);
}
