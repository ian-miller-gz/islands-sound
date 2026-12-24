// SPDX-License-Identifier: AGPL-3.0-or-later
#include "piano.modes.hpp"

auto SOUND::VIEWS::ROLL::papered() -> Flag {
  return GET::staffed() && GET::presentation() == PRESENTATION::STAFF;
}
