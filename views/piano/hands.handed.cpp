// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/carry.hpp>
#include <island/gui/seat.hpp>

#include "piano.handed.hpp"
#include "piano.hands.hpp"
#include "piano.internal.hpp"

namespace {
using namespace SOUND;
namespace HANDS = SOUND::VIEWS::ROLL::HANDS;

auto rowed(const String &id) -> Whole {
  return id.empty() ? NONE
                    : GUI::SAC::SEAT::row(id, VIEWS::ROLL::board().c_str());
}

}  // namespace

auto SOUND::VIEWS::ROLL::HANDS::handled() -> Flag {
  const Stroke &hand = GET::stroke();
  return hand.standing || hand.lifted || GET::hold().row != NONE ||
         !GUI::SAC::CARRY::GET::carried(document()).empty();
}

auto SOUND::VIEWS::ROLL::HANDS::handed() -> Vector<Whole> {
  if (!handled()) return {};
  Vector<Whole> rows = chosen(document());
  for (const Whole row :
       {GET::hold().row, ::rowed(GET::stroke().target),
        ::rowed(String(GUI::SAC::CARRY::GET::carried(document())))})
    if (row != NONE) rows.push_back(row);
  std::ranges::sort(rows);
  rows.erase(std::ranges::unique(rows).begin(), rows.end());
  return rows;
}
