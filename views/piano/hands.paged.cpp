// SPDX-License-Identifier: AGPL-3.0-or-later
#include "piano.hands.hpp"
#include "piano.places.hpp"
#include "piano.spaces.hpp"
#include "sheet/sheet.hpp"

auto SOUND::VIEWS::ROLL::HANDS::paged(
  Whole row, const Pip &pip, const GUI::SAC::CARRY::Drop &landing) -> Shift {
  const SYSTEMS::Place place = SYSTEMS::placed(pip.at);
  const Float lane = ROWS::lane(pip.pitch, pip.at), half = HALF * SPACE;
  const SHEET::Seat *seat = SHEET::GET::seat(row);
  const GUI::Position rest =
    seat != nullptr
      ? GUI::Position{seat->x, seat->y}
      : GUI::Position{place.x, place.y + (lane + LIFT) * place.size};
  const GUI::Position from = {
    place.x, place.y + (lane + HALF * STEP) * place.size};
  GUI::Position to = {
    from.x + landing.at.x - rest.x, from.y + landing.at.y - rest.y};
  const SYSTEMS::System &under =
    SYSTEMS::GET::systems()[SYSTEMS::GET::held(to.y)];
  to.x += half * (place.size - under.size);
  const SYSTEMS::Travel way = SYSTEMS::travelled(from, to);
  return {stepped(way.pulses), way.rows};
}
