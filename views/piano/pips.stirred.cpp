// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "piano.handed.hpp"
#include "piano.modes.hpp"
#include "piano.pips.hpp"

auto SOUND::VIEWS::ROLL::stirred(
  Seated &held, const Vector<Pip> &drawn, Flag again) -> Vector<Whole> {
  Vector<Whole> handed = HANDS::handed();
  std::erase_if(handed, [&](Whole row) { return row >= drawn.size(); });
  const Flag turned = std::exchange(held.turn, GET::turn()) != GET::turn();
  if (!turned && !again) return handed;
  const Flag grounded =
    std::exchange(held.ground, GET::ground()) != GET::ground();
  const Flag all = again || grounded || held.pips.size() != drawn.size();
  Vector<Whole> rows;
  for (Whole row = 0; row < drawn.size(); ++row)
    if (
      all || !(held.pips[row] == drawn[row]) ||
      std::ranges::binary_search(handed, row))
      rows.push_back(row);
  held.pips = drawn;
  return rows;
}
