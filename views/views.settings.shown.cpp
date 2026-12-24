// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <format>

#include "../text.hpp"
#include "views.settings.colours.hpp"

namespace {
using namespace SOUND;
namespace PICKERS = VIEWS::COLOURS::PICKERS;
using DRESS::Main;

constexpr STRING::Hot BOARD = "board", KNOB = "knob", INK = "knob.ink",
                      HEX = "hex";
constexpr STRING::Hot LIGHT = "settings.ground.light";
constexpr STRING::Hot PAIR = "settings.highlight.pair";
constexpr STRING::Hot PAIRED = "settings.highlight.paired";
constexpr STRING::Hot FOLLOWS = "settings.highlight.follows";
constexpr STRING::Hot SHARE = "{:.0f}";
constexpr Float HALF = 0.5f, WHOLE = 1.0f, HUNDRED = 100.0f;

void marked(GUI::Handle page, Main which) {
  const PICKERS::Spot spot = PICKERS::spot(which, PICKERS::held(which));
  const String board = PICKERS::named(which, ::BOARD);
  const String knob = PICKERS::named(which, ::KNOB);
  const Float side = GUI::GET::extent(page, board.c_str()).w;
  const Float wide = GUI::GET::extent(page, knob.c_str()).w;
  const auto seat = [&](Float at) {
    return std::round(((at + ::WHOLE) * side - wide) * ::HALF);
  };
  const GUI::Position corner = GUI::GET::position(page, board.c_str());
  GUI::set(
    page, knob.c_str(),
    GUI::Position{corner.x + seat(spot.x), corner.y + seat(spot.y)});
  GUI::set(page, PICKERS::named(which, ::INK).c_str(), PICKERS::colored(which));
}

void dressed(GUI::Handle page, Main which) {
  PICKERS::read(which);
  PICKERS::drawn(page, which, PICKERS::held(which).light);
  ::marked(page, which);
  const String hex = PICKERS::named(which, ::HEX);
  GUI::set(
    page, hex.c_str(), GUI::Text{DRESS::spelled(PICKERS::colored(which))});
}

}  // namespace

void SOUND::VIEWS::COLOURS::PICKERS::stood(GUI::Handle page) {
  for (Main which : MAINS) ::dressed(page, which);
  const Float light = std::round(held(Main::GROUND).light * ::HUNDRED);
  GUI::set(page, ::LIGHT, GUI::Value{light});
  GUI::set(page, ::LIGHT, GUI::Text{std::format(::SHARE, light)});
  const Flag own = worn().paired;
  GUI::set(page, ::PAIR, GUI::Text{TEXT::get(own ? ::PAIRED : ::FOLLOWS)});
}
