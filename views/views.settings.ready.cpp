// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../text.hpp"
#include "views.settings.colours.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot CARD = "settings.ready.{}";
constexpr STRING::Hot ACCENT = "settings.ready.{}.accent";
constexpr STRING::Hot HIGHLIGHT = "settings.ready.{}.highlight";
constexpr STRING::Hot NAME = "settings.ready.{}.name";
constexpr STRING::Hot THEMES = "settings.themes";
constexpr STRING::Hot CHOSEN = "ink";
constexpr STRING::Hot RESTING = "muted";
constexpr Float RIM = 2.0f, HAIR = 0.5f;

void inked(GUI::Handle page, const String &id, const GFX::Color &color) {
  GUI::set(page, id.c_str(), color);
}

void dressed(GUI::Handle page, Whole at, const DRESS::Ready &ready) {
  const DRESS::Choice &choice = ready.choice;
  const Flag on = choice == VIEWS::COLOURS::worn();
  const String card = std::format(::CARD, at);
  ::inked(page, card, choice.ground);
  GUI::set(page, card.c_str(), GUI::Hover{choice.ground});
  GUI::set(page, card.c_str(), GUI::Press{choice.ground});
  GUI::set(page, card.c_str(), GUI::Edge{choice.accent});
  GUI::set(page, card.c_str(), GUI::Border{on ? ::RIM : ::HAIR});
  ::inked(page, std::format(::ACCENT, at), choice.accent);
  ::inked(page, std::format(::HIGHLIGHT, at), choice.highlight);
  const String name = std::format(::NAME, at);
  GUI::set(
    page, name.c_str(),
    GUI::Text{TEXT::get(String(::THEMES) + '.' + ready.name)});
  GUI::set(page, name.c_str(), GUI::Style{on ? ::CHOSEN : ::RESTING});
}

}  // namespace

void SOUND::VIEWS::COLOURS::READY::stood(GUI::Handle page) {
  const auto themes = DRESS::ready(GUI::GET::theme());
  for (Whole at = 0; at < themes.size(); ++at) ::dressed(page, at, themes[at]);
}

auto SOUND::VIEWS::COLOURS::READY::turned(GUI::Handle page) -> Flag {
  const auto themes = DRESS::ready(GUI::GET::theme());
  for (Whole at = 0; at < themes.size(); ++at) {
    if (!GUI::GET::clicked(page, std::format(::CARD, at).c_str())) continue;
    wear(themes[at].choice);
    return true;
  }
  return false;
}
