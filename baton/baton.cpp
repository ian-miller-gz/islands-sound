// SPDX-License-Identifier: AGPL-3.0-or-later
#include "baton.hpp"

void SOUND::BATON::pass(Baton &baton) {
  baton.given.store(true);
  baton.back.release();
}

auto SOUND::BATON::taken(Baton &baton) -> Flag {
  if (!baton.given.load()) return false;
  wait(baton);
  return true;
}

void SOUND::BATON::wait(Baton &baton) {
  baton.back.acquire();
  baton.given.store(false);
}

auto SOUND::BATON::wait(Baton &baton, std::chrono::milliseconds most) -> Flag {
  if (!baton.back.try_acquire_for(most)) return false;
  baton.given.store(false);
  return true;
}
