// SPDX-License-Identifier: AGPL-3.0-or-later
#include "control.missed.hpp"

#include <threads/shared.hpp>

#include "control.hpp"

namespace {
using namespace SOUND;

constexpr Whole LEAST = RATE / 4;

THREADS::Shared<Flag> changed{false};

Whole brought = 0;

}  // namespace

void SOUND::CONTROL::replugged() { ::changed.store(true); }

auto SOUND::CONTROL::missed(const PACE::Line &line, Whole reached) -> Whole {
  if (!::changed.load()) return 0;
  const Whole due = PACE::count(line, PACE::framed(PACE::instant()));
  const Flag gone = due != NONE && due > reached + ::LEAST;
  if (::brought == 0) ::brought = reached;
  if (!gone && reached - ::brought < RATE) return 0;
  ::brought = 0;
  ::changed.store(false);
  return gone ? due - reached : 0;
}
