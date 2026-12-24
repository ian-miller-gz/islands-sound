// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "piano.pips.hpp"
#include "piano.rows.get.hpp"

auto SOUND::VIEWS::ROLL::boxed(const Pip &pip) -> Box {
  const SYSTEMS::Place at = SYSTEMS::placed(pip.at);
  const Float lane = ROWS::GET::ladder().lane(pip.pitch, pip.at);
  const Float side = SPACE * at.size;
  if (GET::staffed())
    return {{at.x, at.y + (lane + LIFT) * at.size}, {side, side}};
  return {{at.x, at.y + lane}, {wide(pip.length), TALL}};
}

auto SOUND::VIEWS::ROLL::shaded(const Pip &pip) -> Box {
  const Box box = boxed(pip);
  if (!GET::staffed()) return box;
  const Float inset = (SPACE - STEP) * HALF;
  return {{box.at.x + inset, box.at.y + inset}, {STEP, STEP}};
}

auto SOUND::VIEWS::ROLL::wide(Whole length) -> Float {
  const SYSTEMS::Piece piece = SYSTEMS::cut(0, length).front();
  return std::max(piece.to - piece.from, LEAST / scaled());
}
