// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../commands.hpp"
#include "views.internal.hpp"
#include "views.presets.hpp"

namespace {
using namespace SOUND;
namespace PRESETS = SOUND::VIEWS::PRESETS;

constexpr STRING::Hot ASK = "preset.ask";
constexpr STRING::Hot HEAD = "preset.ask.head";
constexpr STRING::Hot KEEP = "preset.keep";
constexpr STRING::Hot TAKE = "preset.take";
constexpr STRING::Hot SHED = "preset.shed";
constexpr STRING::Hot CLOSE = "preset.close";
constexpr STRING::Hot DOOR = "preset";
constexpr STRING::Hot TITLE = "Presets of {}";

String whose;

void lower(GUI::Handle page) {
  if (String(GUI::GET::editing(page)) == PRESETS::NAME) GUI::edit(page, "");
  ::whose.clear();
}

auto marked(GUI::Handle page) -> String {
  const Whole row = GUI::GET::cursor(page, PRESETS::ROWS);
  return row < PRESETS::names().size() ? PRESETS::names()[row] : String();
}

void rowed(GUI::Handle page) {
  const Vector<String> &names = PRESETS::names();
  const Whole first = GUI::GET::first(page, PRESETS::ROWS);
  for (Whole row = 0; first + row < names.size(); ++row) {
    const String cell = std::format("{}.{}.name", PRESETS::ROWS, row);
    if (!GUI::GET::visibility(page, cell.c_str())) break;
    GUI::set(page, cell.c_str(), GUI::Text{names[first + row]});
  }
}

}  // namespace

void SOUND::VIEWS::PRESETS::raise(const String &node) {
  const GUI::Handle page = document();
  if (COMMANDS::PRESETS::plug(node).empty()) return;
  ::whose = node;
  GUI::set(page, ::HEAD, GUI::Text{std::format(::TITLE, VIEWS::named(node))});
  GUI::set(page, NAME, GUI::Text{String()});
  GUI::set(page, ROWS, GUI::Cursor{GUI::Cursor::NONE});
  listed(page, node, String());
  GUI::edit(page, NAME);
}

auto SOUND::VIEWS::PRESETS::raised() -> Flag { return !::whose.empty(); }

void SOUND::VIEWS::presets() {
  const GUI::Handle page = document();
  if (PRESETS::raised() && COMMANDS::PRESETS::plug(::whose).empty())
    ::lower(page);
  GUI::set(page, ::ASK, GUI::Visibility{PRESETS::raised()});
  if (!PRESETS::raised()) return;
  ::rowed(page);
  const String name = ::marked(page);
  if (
    GUI::GET::committed(page, PRESETS::NAME) || GUI::GET::clicked(page, ::KEEP))
    return PRESETS::kept(page, ::whose);
  const Flag took = GUI::GET::activated(page, PRESETS::ROWS);
  if (!name.empty() && (took || GUI::GET::clicked(page, ::TAKE)))
    return PRESETS::taken(page, ::whose, name);
  if (!name.empty() && GUI::GET::clicked(page, ::SHED))
    return PRESETS::shed(page, ::whose, name);
  if (GUI::GET::clicked(page, ::CLOSE) || VIEWS::elsewhere(::DOOR, ::ASK))
    ::lower(page);
}
