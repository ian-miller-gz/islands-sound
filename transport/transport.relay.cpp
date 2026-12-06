// SPDX-License-Identifier: AGPL-3.0-or-later
#include "transport.internal.hpp"

auto SOUND::TRANSPORT::torn() -> THREADS::Shared<Whole> & {
  static THREADS::Shared<Whole> count{0};
  return count;
}

auto SOUND::TRANSPORT::relayed() -> Whole { return torn().load(); }
