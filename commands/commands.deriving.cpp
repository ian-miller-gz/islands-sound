// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../cache.hpp"
#include "../timeline.hpp"
#include "commands.offer.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot NAME = "deriving";
constexpr STRING::Hot HELP = "counts the stretched takes being made";
constexpr STRING::Hot LINE = "deriving {} pending {} made {}";
constexpr STRING::Hot READS = "recordings";
constexpr STRING::Hot TELLS = "counts the recordings still being read";
constexpr STRING::Hot WAITING = "recordings {} pending {} read {}";
constexpr STRING::Hot STORE = "cache", LIMIT = "limit";
constexpr STRING::Hot KEEPS =
  "cache [limit <bytes>]: the stretched audio kept on disk";
constexpr STRING::Hot KEPT =
  "cache {} limit {} used {} files {} read {} written {}";
constexpr Whole STATED = 3;
constexpr STRING::Hot BUSY = "busy";
constexpr STRING::Hot IDLE = "idle";

void deriving(SHELL::Session &session) {
  const Whole pending = TIMELINE::DERIVE::pending();
  session.print(
    std::format(
      ::LINE, pending == 0 ? ::IDLE : ::BUSY, pending,
      TIMELINE::DERIVE::made()));
}

void recordings(SHELL::Session &session) {
  const Whole pending = TIMELINE::READING::pending();
  session.print(
    std::format(
      ::WAITING, pending == 0 ? ::IDLE : ::BUSY, pending,
      TIMELINE::READING::read()));
}

void cache(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() == ::STATED && said[1] == ::LIMIT)
    CACHE::limit(STRING::number<CACHE::Bits>(said[2]));
  namespace GET = CACHE::GET;
  session.print(
    std::format(
      ::KEPT, GET::busy() ? ::BUSY : ::IDLE, GET::limit(), GET::used(),
      GET::files(), GET::read(), GET::written()));
}

[[maybe_unused]] const Flag offered = COMMANDS::offer(
  {{::NAME, ::HELP, ::deriving},
   {::READS, ::TELLS, ::recordings},
   {::STORE, ::KEEPS, ::cache}});

}  // namespace
