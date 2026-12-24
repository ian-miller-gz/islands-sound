// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../commands.hpp"
#include "../text.hpp"
#include "../timeline.hpp"
#include "views.ask.hpp"
#include "views.file.hpp"
#include "views.hpp"
#include "views.raised.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot PANEL = "told";
constexpr STRING::Hot LABEL = "told.label";
constexpr STRING::Hot JOIN = ", ";
constexpr Whole LONGEST = 76;

constexpr STRING::Hot STRETCHING = "told.stretching";
constexpr STRING::Hot READING = "told.reading";
constexpr STRING::Hot AWAITS = "told.await.running";
constexpr STRING::Hot FIRST = "told.await.reading";

String standing, working;
Flag fresh = false;

auto folded(const String &lines) -> String {
  String line;
  for (const char letter : lines)
    line += letter == '\n' ? String(::JOIN) : String(1, letter);
  return VIEWS::FILE::fitted(line, ::LONGEST);
}

}  // namespace

namespace {

auto worked() -> String {
  const String file = TIMELINE::READING::named();
  if (VIEWS::TOLD::awaited())
    return ::folded(
      TEXT::fill(
        file.empty() ? ::AWAITS : ::FIRST, TEXT::get(COMMANDS::AWAIT::held())));
  if (!file.empty()) return ::folded(TEXT::fill(::READING, file));
  if (TIMELINE::DERIVE::pending() == 0) return {};
  return ::folded(TEXT::get(::STRETCHING));
}

void deriving() {
  const String now = ::worked();
  const String last = std::exchange(::working, now);
  if (!now.empty() && now != last) return VIEWS::TOLD::say(now);
  if (now.empty() && ::standing == last) ::standing.clear();
}

void dropped() {
  for (const String &line : {COMMANDS::absented(), COMMANDS::AWAIT::told()})
    if (!line.empty()) VIEWS::TOLD::say(line);
}

}  // namespace

void SOUND::VIEWS::TOLD::say(const String &lines) {
  ::standing = ::folded(lines);
  ::fresh = true;
}

void SOUND::VIEWS::TOLD::frame() {
  const GUI::Handle page = document();
  ::deriving();
  ::dropped();
  if (!::fresh && GUI::GET::pressed(page))
    ::standing = awaited() ? ::working : String();
  ::fresh = false;
  GUI::set(page, ::PANEL, GUI::Visibility{!::standing.empty()});
  GUI::set(page, ::LABEL, GUI::Text{::standing});
}

auto SOUND::VIEWS::TOLD::awaited() -> Flag {
  return *COMMANDS::AWAIT::held() != '\0';
}

void SOUND::VIEWS::TOLD::keys() {
  if (!awaited()) return;
  const WINDOWS::Stand stand(WINDOWS::fronted());
  if (RAISED::up() || RAISED::listed() || MENU::standing()) return;
  if (VIEWS::escaped()) COMMANDS::AWAIT::cancel();
}

auto SOUND::VIEWS::TOLD::stated() -> String {
  return ::standing.empty() ? String() : "told " + ::standing;
}
