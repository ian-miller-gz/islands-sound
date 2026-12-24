// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../../score.hpp"
#include "../../../transport.hpp"
#include "../piano.hands.hpp"
#include "sheet.ink.hpp"
#include "sheet.page.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

constexpr Float STILL = 4.0f;
constexpr STRING::Hot SHADE = ".shade";

auto rested(const ROLL::HANDS::Stroke &hand) -> Flag {
  const Float reach = ::STILL / ROLL::scaled();
  return std::abs(hand.to.x - hand.from.x) < reach &&
         std::abs(hand.to.y - hand.from.y) < reach;
}

auto bared(const ROLL::HANDS::Stroke &hand) -> Flag {
  if (ROLL::MODE::held() == ROLL::MODE::DRAW) return false;
  return hand.target.empty() || hand.target.ends_with(::SHADE);
}

auto staffed(const SHEET::Row &row, GUI::Position at) -> Flag {
  const SHEET::Sheet &sheet = SHEET::GET::sheet();
  const SHEET::Row own = SHEET::INK::own(row);
  const Float down = at.y / row.size, across = at.x / row.size;
  const Float top = SHEET::INK::down(own, sheet.staves.front().top);
  const Float foot =
    SHEET::INK::down(own, sheet.staves.back().top + SHEET::SPAN);
  const SHEET::Measure &last = sheet.measures[row.last - 1];
  return down >= top && down <= foot && across <= last.x + last.wide;
}

}  // namespace

void SOUND::VIEWS::ROLL::SHEET::pointed() {
  const HANDS::Stroke &hand = HANDS::GET::stroke();
  if (!papered() || !hand.lifted || !hand.opened) return;
  if (!::rested(hand) || !::bared(hand)) return;
  const Sheet &sheet = GET::sheet();
  const Row &row = sheet.rows[SYSTEMS::GET::held(hand.to.y)];
  if (!::staffed(row, hand.to)) return;
  const Whole pulse = sheet.bars[barring(timed(row, hand.to.x))].at;
  TRANSPORT::locate(SCORE::framed(pulse, TRANSPORT::held().tempos));
}
