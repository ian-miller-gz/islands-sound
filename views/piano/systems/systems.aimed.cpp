// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include <island/gui/nga.hpp>

#include "../piano.internal.hpp"
#include "../piano.park.hpp"
#include "systems.hpp"

namespace {
using namespace SOUND;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

struct Spot {
  Whole pulse = NONE;
  Float share = 0.0f, under = 0.0f;
};

VIEWS::Sided<Spot> aims;

auto pan() -> GUI::NGA::Pan {
  return GUI::NGA::GET::pan(VIEWS::document(), VIEWS::ROLL::board().c_str());
}

auto down() -> Float {
  const String id = VIEWS::ROLL::board();
  return GUI::NGA::GET::zoom(VIEWS::document(), id.c_str()).down;
}

}  // namespace

void SOUND::VIEWS::ROLL::SYSTEMS::aimed(const GUI::NGA::Wheel &turn) {
  if (!turn.control || !papered()) return;
  const System &row = GET::systems()[GET::held(turn.down)];
  ::aims() = {
    timed({turn.across, turn.down}), (turn.down - row.north) / row.deep,
    (turn.down - ::pan().y) * ::down()};
}

auto SOUND::VIEWS::ROLL::SYSTEMS::regained() -> Flag {
  const Spot aim = std::exchange(::aims(), Spot{});
  if (aim.pulse == NONE || !papered()) return false;
  const System &row = GET::systems()[placed(aim.pulse).system];
  const Float y = row.north + aim.share * row.deep;
  bound();
  GUI::NGA::set(
    document(), board().c_str(),
    GUI::NGA::Pan{::pan().x, y - aim.under / ::down()});
  return true;
}
