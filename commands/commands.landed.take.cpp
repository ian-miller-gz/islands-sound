// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "commands.landed.hpp"

namespace {

SOUND::COMMANDS::Outcome last;

}  // namespace

void SOUND::COMMANDS::land() {
  CONTROL::Take &take = CONTROL::landed();
  const Flag kept = LANDED::laid(take);
  JOURNAL::settle(kept);
  ::last = {::last.takes + 1, JOURNAL::GET::lost(), kept};
  take.sound = {};
}

auto SOUND::COMMANDS::outcome() -> const Outcome & { return ::last; }
