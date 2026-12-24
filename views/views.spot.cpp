// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.hpp"

auto SOUND::VIEWS::spot() -> GUI::Position {
  return GUI::GET::spot(document());
}
