// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/nga.hpp>

#include "piano.loudness.hpp"

namespace {
using namespace SOUND;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

constexpr Whole LAST = 1;

VIEWS::Sided<Whole> held;
VIEWS::Sided<Whole> born;

}  // namespace

void SOUND::VIEWS::ROLL::LOUDNESS::watch(GUI::Handle page) {
  if (VIEWS::reborn(::born())) ::held() = 0;
  const String board = ROLL::board();
  const GUI::NGA::Ask rested = GUI::NGA::GET::hovered(page, board.c_str());
  if (!rested.board.empty()) ::held() = SYSTEMS::GET::held(rested.y);
  ::held() = std::min(::held(), SYSTEMS::GET::systems().size() - ::LAST);
}

auto SOUND::VIEWS::ROLL::LOUDNESS::GET::system() -> Whole { return ::held(); }
