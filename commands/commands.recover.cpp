// SPDX-License-Identifier: AGPL-3.0-or-later
#include <chrono>
#include <utility>

#include "../control.hpp"
#include "../graph.hpp"
#include "../history.hpp"
#include "../inventory.hpp"
#include "../journal.hpp"
#include "../session.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "../commands.hpp"
#include "commands.session.hpp"

namespace {
using namespace SOUND;
using Clock = std::chrono::steady_clock;

constexpr auto PERIOD = std::chrono::seconds(1);
constexpr auto LONGEST = std::chrono::seconds(10);
constexpr auto RESPITE = std::chrono::minutes(1);

Whole written = NONE, seen = NONE, clean = 0;
Flag loose = false, primed = false, lacking = false;
Clock::time_point stamp, since;

void put(Flag lacks) {
  ::written = COMMANDS::moved();
  ::lacking = lacks;
  if (lacks) ::stamp = ::since = Clock::now() + ::RESPITE;
}

void stated(Whole lost) {
  const Flag stood = SESSION::recover(
    SESSION::held().name, TRANSPORT::held(), TIMELINE::held(),
    INVENTORY::held(), GRAPH::held(), CONTROL::held(), HISTORY::held());
  if (stood && lost == 0) JOURNAL::retire();
  ::put(!stood || lost != 0);
}

void stated() { ::stated(INVENTORY::house(SESSION::held().name).lost); }

void noted(Whole now) {
  if (now == ::seen) return;
  ::stamp = Clock::now();
  if (::seen == ::written) ::since = ::stamp;
  ::seen = now;
}

auto resting() -> Flag {
  const Clock::time_point now = Clock::now();
  return now - ::stamp >= ::PERIOD || now - ::since >= ::LONGEST;
}

}  // namespace

void SOUND::COMMANDS::settled(Flag lacking) {
  ::stamp = ::since = Clock::now();
  ::put(lacking);
  ::seen = ::clean = ::written;
  ::primed = false;
  ::loose = lacking;
  OWED::settled();
  LEAVING::settled(lacking);
}

auto SOUND::COMMANDS::secured() -> Flag {
  return moved() == ::written && !::lacking;
}

auto SOUND::COMMANDS::dirty() -> Flag { return ::loose || moved() != ::clean; }

void SOUND::COMMANDS::loosed() { ::loose = true; }

void SOUND::COMMANDS::checkpoint() {
  INVENTORY::HOUSING::tend();
  owed();
  ::noted(moved());
  if (!::resting()) return;
  if (!std::exchange(::primed, true)) SESSION::primed();
  if (!secured() && !INVENTORY::HOUSING::owed(SESSION::held().name))
    ::stated(INVENTORY::loose());
}

auto SOUND::COMMANDS::checkpointed() -> Whole {
  owed();
  ::stated();
  return ::written;
}
