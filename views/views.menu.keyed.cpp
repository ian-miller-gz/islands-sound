// SPDX-License-Identifier: AGPL-3.0-or-later
#include <charconv>

#include <island/gui/nga.hpp>

#include "../boards.hpp"
#include "views.menu.acts.hpp"

namespace {
using namespace SOUND;

constexpr Whole SUMMON = 10;
constexpr VIEWS::Chord KEYED = {
  .action = INPUT::KEYS::HOTKEY, .code = ::SUMMON, .shift = true};

VIEWS::WINDOWS::Each<String> parked;

auto numbered(const String &rest) -> Whole {
  Whole n = NONE;
  const char *end = rest.data() + rest.size();
  const auto [stop, fault] = std::from_chars(rest.data(), end, n);
  if (fault != std::errc{} || stop == rest.data()) return NONE;
  return stop == end || *stop == '.' ? n : NONE;
}

auto under(const String &target, STRING::Hot list) -> Whole {
  const String head = String(list) + ".";
  if (!target.starts_with(head)) return NONE;
  return ::numbered(target.substr(head.size()));
}

}  // namespace

void SOUND::VIEWS::MENU::park(GUI::Handle page, const String &cell) {
  ::parked() = cell;
  GUI::edit(page, "");
}

auto SOUND::VIEWS::MENU::GET::door() -> String { return ::parked(); }

void SOUND::VIEWS::MENU::keys() {
  if (::parked().empty()) return;
  const GUI::Handle page = document();
  if (standing() && VIEWS::escaped()) lower();
  if (standing()) return;
  if (GUI::GET::editing(page).empty())
    GUI::edit(page, ::parked().c_str(), false);
  ::parked().clear();
}

auto SOUND::VIEWS::MENU::asked(GUI::Handle page, STRING::Hot list) -> Whole {
  const GUI::NGA::Ask ask = GUI::NGA::GET::asked(page);
  if (!ask.asked || !ask.board.empty()) return NONE;
  const Whole n = ::under(ask.target, list);
  return n == NONE ? NONE : GUI::GET::first(page, list) + n;
}

auto SOUND::VIEWS::MENU::keyed(GUI::Handle page, STRING::Hot list) -> Whole {
  const String cell = GUI::GET::editing(page);
  const Whole n = ::under(cell, list);
  if (n == NONE || GUI::GET::seated(page)) return NONE;
  if (!VIEWS::chorded(::KEYED)) return NONE;
  park(page, cell);
  return GUI::GET::first(page, list) + n;
}

auto SOUND::VIEWS::MENU::summoned(GUI::Handle page) -> Flag {
  return GUI::GET::editing(page).empty() && VIEWS::chorded(::KEYED);
}
