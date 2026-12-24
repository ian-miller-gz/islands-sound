// SPDX-License-Identifier: AGPL-3.0-or-later
#include "piano.bars.hpp"
#include "piano.park.hpp"
#include "piano.spans.hpp"
#include "sheet/sheet.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

constexpr Float ORIGIN = 0.0f;

auto home() -> GUI::Position {
  return GUI::GET::origin(VIEWS::document(), ROLL::board().c_str());
}

auto pan() -> GUI::NGA::Pan {
  return GUI::NGA::GET::pan(VIEWS::document(), ROLL::board().c_str());
}

auto boarded(GUI::Position at) -> GUI::Position {
  const GUI::Position home = ::home();
  const GUI::NGA::Pan pan = ::pan();
  return {
    (at.x - home.x) / ROLL::scaled() + pan.x,
    (at.y - home.y) / ROLL::scaled() + pan.y};
}

auto barred(Whole pulse) -> ROLL::BARS::Bar {
  const SHEET::Bar &bar = SHEET::GET::sheet().bars[SHEET::barring(pulse)];
  return {.from = bar.at, .to = bar.at + bar.length};
}

auto within(GUI::Position point) -> ROLL::BARS::Bar {
  const Whole system = SYSTEMS::GET::held(point.y);
  const SYSTEMS::System &row = SYSTEMS::GET::systems()[system];
  const Float east = SYSTEMS::edged(system, row.last);
  const Flag down = point.y >= row.north && point.y < row.north + row.deep;
  if (!down || point.x < ::ORIGIN || point.x > east) return {};
  return ::barred(SYSTEMS::timed(point));
}

}  // namespace

auto SOUND::VIEWS::ROLL::BARS::pointed(const GUI::NGA::Ask &ask) -> Bar {
  const Flag over =
    ask.board.empty() && ask.target.starts_with(RULER::overlay() + ".");
  if (ask.board != board() && !over) return {};
  return ::within(::boarded({ask.x, ask.y}));
}

auto SOUND::VIEWS::ROLL::BARS::played() -> Bar {
  return ::barred(opened(VIEWS::clock()));
}

auto SOUND::VIEWS::ROLL::BARS::hung(const Bar &bar) -> GUI::Position {
  const SYSTEMS::Piece lies = SYSTEMS::cut(bar.from, bar.to).front();
  const GUI::Position home = ::home();
  const GUI::NGA::Pan pan = ::pan();
  const Float middle = lies.top + lies.deep * HALF;
  return {
    home.x + (lies.from - pan.x) * scaled(),
    home.y + (middle - pan.y) * scaled()};
}

void SOUND::VIEWS::ROLL::BARS::revealed(const Bar &bar) {
  const SYSTEMS::System &row =
    SYSTEMS::GET::systems()[SYSTEMS::placed(bar.from).system];
  const GUI::NGA::Pan held = ::pan();
  const Sight sight = ROLL::sight();
  const Float over =
    GUI::GET::measured(document(), strip().c_str()).h / scaled();
  const Flag above = row.north < held.y + sight.from;
  const Flag below = row.north + over > held.y + sight.to;
  if (!above && !below) return;
  GUI::NGA::set(
    document(), board().c_str(), GUI::NGA::Pan{held.x, row.north - sight.from});
}
