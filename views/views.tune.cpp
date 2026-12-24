// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "views.tune.hpp"

void SOUND::VIEWS::tuned(
  Whole track, Whole lane, Whole placement, Float strength) {
  COMMANDS::TUNE::cancel();
  if (strength <= TIMELINE::TUNE::LEAST)
    COMMANDS::untuned(track, lane, placement);
  else
    COMMANDS::TUNE::ask(track, lane, placement, strength);
}

auto SOUND::VIEWS::tuning(Whole track, Whole lane, Whole placement) -> Flag {
  return COMMANDS::TUNE::asked(track, lane, placement);
}
