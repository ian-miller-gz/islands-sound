// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <island/gui/seat.hpp>

#include "piano.hands.hpp"
#include "piano.loudness.hpp"

namespace {
using namespace SOUND;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

constexpr Whole LAST = 1;

VIEWS::Sided<Whole> held;
VIEWS::Sided<Whole> born;

auto shown(Whole row) -> Whole {
  if (!VIEWS::ROLL::papered()) return row;
  const SYSTEMS::Seen seen = SYSTEMS::GET::seen();
  const Whole first = SYSTEMS::placed(seen.from).system;
  const Whole last = SYSTEMS::placed(seen.to - ::LAST).system;
  return std::clamp(row, first, std::max(first, last));
}

auto pressed(GUI::Handle page) -> Whole {
  if (!GUI::GET::pressed(page)) return NONE;
  const String board = VIEWS::ROLL::board();
  const Vector<VIEWS::ROLL::Pip> &drawn = VIEWS::ROLL::plates();
  for (const GUI::Event &event : GUI::GET::events(page)) {
    if (event.kind != GUI::Event::PRESSED) continue;
    const Whole row = GUI::SAC::SEAT::row(String(event.id), board.c_str());
    if (row < drawn.size()) return SYSTEMS::placed(drawn[row].at).system;
  }
  return NONE;
}

}  // namespace

void SOUND::VIEWS::ROLL::LOUDNESS::watch(GUI::Handle page) {
  if (VIEWS::reborn(::born())) ::held() = 0;
  const HANDS::Stroke &hand = HANDS::GET::stroke();
  if (const Whole row = ::pressed(page); row != NONE) ::held() = row;
  if (hand.standing) ::held() = SYSTEMS::GET::held(hand.from.y);
  const Whole last = SYSTEMS::GET::systems().size() - ::LAST;
  ::held() = std::min(::shown(::held()), last);
}

auto SOUND::VIEWS::ROLL::LOUDNESS::GET::system() -> Whole { return ::held(); }
