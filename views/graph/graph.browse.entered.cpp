// SPDX-License-Identifier: AGPL-3.0-or-later
#include <chrono>

#include "graph.browse.internal.hpp"

namespace {
using namespace SOUND;
using Clock = std::chrono::steady_clock;

constexpr std::chrono::milliseconds DOUBLE{400};

Whole opened = NONE;
Clock::time_point since;

}  // namespace

void SOUND::VIEWS::WIRED::BROWSE::entered(Whole row) {
  ::opened = row;
  ::since = Clock::now();
}

auto SOUND::VIEWS::WIRED::BROWSE::echoed(Whole row) -> Flag {
  const Flag echo = row == ::opened && Clock::now() - ::since <= ::DOUBLE;
  ::opened = NONE;
  return echo;
}
