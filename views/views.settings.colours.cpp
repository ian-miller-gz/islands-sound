// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <sstream>

#include "views.hpp"
#include "views.settings.colours.hpp"
#include "views.settings.hpp"

namespace {
using namespace SOUND;
namespace COLOURS = VIEWS::COLOURS;

constexpr GUI::Theme SHADES[] = {GUI::LIGHT, GUI::DARK};
constexpr STRING::Hot KEYS[] = {"light", "dark"};
constexpr STRING::Hot RESTING = "default";
constexpr STRING::Hot PAIR = "{} {}";
constexpr STRING::Hot TOLD = "colours light {} dark {}";
constexpr STRING::Hot RESET = "settings.reset";

DRESS::Choice choices[std::size(SHADES)];
Whole born = 0;
Flag loose = false;

auto spelled(GUI::Theme shade) -> String {
  const DRESS::Choice &choice = ::choices[shade];
  if (choice == DRESS::resting(shade)) return ::RESTING;
  const String two = std::format(
    ::PAIR, DRESS::spelled(choice.ground).substr(1),
    DRESS::spelled(choice.accent).substr(1));
  if (!choice.paired) return two;
  return std::format(::PAIR, two, DRESS::spelled(choice.highlight).substr(1));
}

auto fetched(GUI::Theme shade) -> DRESS::Choice {
  DRESS::Choice choice = DRESS::resting(shade);
  std::istringstream spelled(VIEWS::KEPT::get(::KEYS[shade]));
  String ground, accent, highlight;
  spelled >> ground >> accent >> highlight;
  DRESS::read(ground, choice.ground);
  DRESS::read(accent, choice.accent);
  choice.paired = DRESS::read(highlight, choice.highlight);
  return DRESS::settled(shade, choice);
}

void laid(GUI::Theme shade, const DRESS::Choice &choice) {
  ::choices[shade] = choice;
  GUI::dye(shade, DRESS::derived(shade, choice));
}

}  // namespace

auto SOUND::VIEWS::COLOURS::worn() -> const DRESS::Choice & {
  return ::choices[GUI::GET::theme()];
}

void SOUND::VIEWS::COLOURS::wear(const DRESS::Choice &choice) {
  const GUI::Theme shade = GUI::GET::theme();
  const DRESS::Choice held = DRESS::settled(shade, choice);
  if (held == ::choices[shade]) return;
  ::laid(shade, held);
  ::loose = true;
}

void SOUND::VIEWS::COLOURS::keep() {
  if (!::loose) return;
  for (GUI::Theme shade : ::SHADES) KEPT::put(::KEYS[shade], ::spelled(shade));
  ::loose = false;
}

void SOUND::VIEWS::COLOURS::settled() {
  for (GUI::Theme shade : ::SHADES) ::laid(shade, ::fetched(shade));
  ::loose = false;
}

auto SOUND::VIEWS::COLOURS::told() -> String {
  return std::format(::TOLD, ::spelled(GUI::LIGHT), ::spelled(GUI::DARK));
}

void SOUND::VIEWS::COLOURS::stood(GUI::Handle page) {
  PICKERS::stood(page);
  READY::stood(page);
}

void SOUND::VIEWS::COLOURS::turned(GUI::Handle page) {
  Flag changed = PICKERS::turned(page);
  changed = READY::turned(page) || changed;
  if (GUI::GET::clicked(page, ::RESET)) {
    wear(DRESS::resting(GUI::GET::theme()));
    changed = true;
  }
  if (reborn(::born) || changed) stood(page);
  if (!GUI::GET::held(page)) keep();
}
