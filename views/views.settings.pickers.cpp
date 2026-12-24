// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/nga.hpp>

#include "views.settings.colours.hpp"

namespace {
using namespace SOUND;
namespace COLOURS = VIEWS::COLOURS;
namespace PICKERS = VIEWS::COLOURS::PICKERS;
using DRESS::Main;

constexpr STRING::Hot BOARD = "board", HEX = "hex";
constexpr STRING::Hot LIGHT = "settings.ground.light";
constexpr STRING::Hot PAIR = "settings.highlight.pair";
constexpr Float WHOLE = 1.0f, HUNDRED = 100.0f;

auto stroked(GUI::Handle page, Main which) -> Flag {
  const String board = PICKERS::named(which, ::BOARD);
  GUI::NGA::Ask at = GUI::NGA::GET::stroked(page, board.c_str());
  if (at.board.empty()) at = GUI::NGA::GET::lifted(page, board.c_str());
  if (at.board.empty()) return false;
  const Float side = GUI::GET::extent(page, board.c_str()).w;
  const PICKERS::Spot spot = {
    at.x * 2.0f / side - ::WHOLE, at.y * 2.0f / side - ::WHOLE};
  PICKERS::held(which) = PICKERS::pick(which, spot, PICKERS::held(which).light);
  PICKERS::turned(which);
  return true;
}

auto typed(GUI::Handle page, Main which) -> Flag {
  const String hex = PICKERS::named(which, ::HEX);
  if (!GUI::GET::committed(page, hex.c_str())) return false;
  GFX::Color color = PICKERS::colored(which);
  if (DRESS::read(GUI::GET::text(page, hex.c_str()), color))
    PICKERS::wear(which, color);
  return true;
}

auto lightened(GUI::Handle page) -> Flag {
  const Flag typed = GUI::GET::committed(page, ::LIGHT);
  if (!GUI::GET::dialled(page, ::LIGHT) && !typed) return false;
  const Float read =
    typed ? Float(STRING::number<Whole>(GUI::GET::text(page, ::LIGHT)))
          : GUI::GET::value(page, ::LIGHT);
  PICKERS::held(Main::GROUND).light =
    std::clamp(read / ::HUNDRED, 0.0f, ::WHOLE);
  PICKERS::turned(Main::GROUND);
  return true;
}

auto paired(GUI::Handle page) -> Flag {
  if (!GUI::GET::clicked(page, ::PAIR)) return false;
  DRESS::Choice choice = COLOURS::worn();
  choice.paired = !choice.paired;
  COLOURS::wear(choice);
  return true;
}

}  // namespace

auto SOUND::VIEWS::COLOURS::PICKERS::turned(GUI::Handle page) -> Flag {
  Flag changed = false;
  for (Main which : MAINS) {
    changed = ::stroked(page, which) || changed;
    changed = ::typed(page, which) || changed;
  }
  changed = ::lightened(page) || changed;
  return ::paired(page) || changed;
}
