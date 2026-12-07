// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../text.hpp"
#include "../timeline.hpp"
#include "views.ask.hpp"
#include "views.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot PANEL = "told";
constexpr STRING::Hot LABEL = "told.label";
constexpr STRING::Hot JOIN = ", ";
constexpr STRING::Hot MORE = "…";
constexpr Whole LONGEST = 76;

constexpr STRING::Hot STRETCHING = "told.stretching";

String standing;
Flag fresh = false, stretching = false;

auto folded(const String &lines) -> String {
  String line;
  for (const char letter : lines)
    line += letter == '\n' ? String(::JOIN) : String(1, letter);
  if (line.size() <= ::LONGEST) return line;
  return line.substr(0, ::LONGEST) + ::MORE;
}

}  // namespace

namespace {

void deriving() {
  const Flag busy = TIMELINE::DERIVE::pending() != 0;
  if (busy == ::stretching) return;
  ::stretching = busy;
  if (busy) return VIEWS::TOLD::say(TEXT::get(::STRETCHING));
  if (::standing == ::folded(TEXT::get(::STRETCHING))) ::standing.clear();
}

}  // namespace

void SOUND::VIEWS::TOLD::say(const String &lines) {
  ::standing = ::folded(lines);
  ::fresh = true;
}

void SOUND::VIEWS::TOLD::frame() {
  const GUI::Handle page = document();
  ::deriving();
  if (!::fresh && GUI::GET::pressed(page)) ::standing.clear();
  ::fresh = false;
  GUI::set(page, ::PANEL, GUI::Visibility{!::standing.empty()});
  GUI::set(page, ::LABEL, GUI::Text{::standing});
}

auto SOUND::VIEWS::TOLD::stated() -> String {
  return ::standing.empty() ? String() : "told " + ::standing;
}
