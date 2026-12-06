// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../timeline.hpp"
#include "commands.offer.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot NAME = "deriving";
constexpr STRING::Hot HELP = "counts the stretched takes being made";
constexpr STRING::Hot LINE = "deriving {} pending {} made {}";
constexpr STRING::Hot BUSY = "busy";
constexpr STRING::Hot IDLE = "idle";

void deriving(SHELL::Session &session) {
  const Whole pending = TIMELINE::DERIVE::pending();
  session.print(std::format(
    ::LINE, pending == 0 ? ::IDLE : ::BUSY, pending, TIMELINE::DERIVE::made()));
}

[[maybe_unused]] const Flag offered =
  COMMANDS::offer({{::NAME, ::HELP, ::deriving}});

}  // namespace
