// SPDX-License-Identifier: AGPL-3.0-or-later
#include <chrono>
#include <format>
#include <utility>

#include "../control.hpp"
#include "../graph.hpp"
#include "../history.hpp"
#include "../inventory.hpp"
#include "../session.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "../commands.hpp"
#include "commands.export.hpp"
#include "commands.internal.hpp"

namespace {
using namespace SOUND;
using Clock = std::chrono::steady_clock;

constexpr auto PERIOD = std::chrono::seconds(1);

Whole written = NONE, seen = NONE, clean = 0, offered = 0;
Flag loose = false, owing = false, primed = false;
Flag stood = false, looked = false;
Clock::time_point stamp;

void write() {
  INVENTORY::house(SESSION::held().name);
  SESSION::recover(
    SESSION::held().name, TRANSPORT::held(), TIMELINE::held(),
    INVENTORY::held(), GRAPH::held(), CONTROL::held(), HISTORY::held());
  ::written = COMMANDS::moved();
}

auto look() -> Flag {
  if (std::exchange(::looked, true)) return ::owing;
  ::owing = SESSION::recovered(SESSION::held().name);
  if (::owing) ++::offered;
  return ::owing;
}

}  // namespace

void SOUND::COMMANDS::settled() {
  ::written = ::seen = ::clean = moved();
  ::stamp = Clock::now();
  ::primed = ::loose = false;
  ::stood = true;
  ::owing = ::looked = false;
}

auto SOUND::COMMANDS::offers() -> Whole { return ::offered; }

void SOUND::COMMANDS::leaving() {
  EXPORTS::cancel(true);
  if (!::stood || ::look()) return;
  SESSION::forget(SESSION::held().name);
  orphaned();
}

auto SOUND::COMMANDS::dirty() -> Flag { return ::loose || moved() != ::clean; }

auto SOUND::COMMANDS::owed() -> Flag { return ::look(); }

auto SOUND::COMMANDS::answer(Flag take) -> String {
  if (!::look()) return "no recovery";
  ::owing = false;
  if (take) return recover(SESSION::held().name);
  SESSION::forget(SESSION::held().name);
  return "recovery discarded";
}

void SOUND::COMMANDS::loosed() {
  ::owing = false;
  ::loose = ::looked = true;
}

void SOUND::COMMANDS::checkpoint() {
  ::look();
  const Whole now = moved();
  if (now != ::seen) {
    ::seen = now;
    ::stamp = Clock::now();
  }
  if (::owing || Clock::now() - ::stamp < ::PERIOD) return;
  if (!::primed) {
    ::primed = true;
    SESSION::primed();
  }
  if (now == ::written) return;
  ::write();
}

auto SOUND::COMMANDS::checkpointed() -> Whole {
  ::write();
  return ::written;
}
