// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.internal.hpp"
#include "views.split.internal.hpp"
#include "views.windows.internal.hpp"

auto SOUND::VIEWS::regrown() -> Flag {
  if (WINDOWS::current() == WINDOWS::HOME) return true;
  return beneath() ? SPLIT::seconded().fresh : WINDOWS::fresh();
}
