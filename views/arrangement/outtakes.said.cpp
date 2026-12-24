// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../inventory.hpp"
#include "../../timeline.hpp"
#include "outtakes.hpp"

void SOUND::VIEWS::ARRANGEMENT::outtakes(SHELL::Session &session) {
  const Vector<OUTTAKES::Plate> &shown = OUTTAKES::plates();
  session.print(std::format("kept {}", shown.size()));
  for (Whole row = 0; row < shown.size(); ++row)
    session.print(
      std::format(
        "kept {} track {} lane {} at {} for {}", row, shown[row].track,
        shown[row].lane, shown[row].at, shown[row].frames));
  const Whole chosen = OUTTAKES::chosen();
  if (chosen == NONE) return;
  const OUTTAKES::Plate &one = shown[chosen];
  const auto &clips =
    TIMELINE::held().tracks[one.track].lanes[one.lane].outtakes;
  session.print(
    std::format(
      "take {} {}", chosen,
      TIMELINE::called(INVENTORY::held(), clips[one.out])));
}
