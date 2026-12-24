// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/seat.hpp>

#include "piano.hands.hpp"
#include "piano.modes.hpp"
#include "piano.spaces.hpp"

namespace {
using namespace SOUND;
namespace HANDS = SOUND::VIEWS::ROLL::HANDS;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;
using VIEWS::ROLL::Pip;

const CONSTANTS::Constant WIDE{
  "piano.grip", "Note end grip", 10.0f, 2.0f, 32.0f};
constexpr Float SHARE = 3.0f;
constexpr Float ORIGIN = 0.0f;
constexpr Float LEAST = 2.0f * VIEWS::ROLL::STEP;

auto paged(const Pip &pip) -> HANDS::Grip {
  const SYSTEMS::Place from = SYSTEMS::placed(pip.at);
  const SYSTEMS::Piece last = SYSTEMS::cut(pip.at, pip.at + pip.length).back();
  const SYSTEMS::System &row = SYSTEMS::GET::systems()[last.system];
  const Float grip = ::WIDE * row.size, deep = VIEWS::ROLL::TALL * from.size;
  const Float east = last.to - from.x - grip;
  if (last.system == from.system)
    return {{std::max(east, ::LEAST * from.size), ::ORIGIN}, grip, deep};
  const Float lane =
    VIEWS::ROLL::ROWS::lane(pip.pitch, pip.at) + VIEWS::ROLL::LIFT;
  const Float down = row.top - from.y + lane * (row.size - from.size);
  return {{east, down}, grip, deep};
}

}  // namespace

auto SOUND::VIEWS::ROLL::HANDS::resting(const Pip &pip) -> Grip {
  if (papered()) return ::paged(pip);
  const Float whole = wide(pip.length);
  const Float grip = std::min(Float(::WIDE), whole / ::SHARE);
  return {{whole - grip, ::ORIGIN}, grip, TALL * SYSTEMS::placed(pip.at).size};
}

auto SOUND::VIEWS::ROLL::HANDS::strayed(
  GUI::Handle page, Whole row, GUI::Position at) -> Flag {
  return MODE::held() != MODE::SELECT &&
         GUI::GET::position(
           page, GUI::SAC::SEAT::named(board().c_str(), row).c_str()) != at;
}
