// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "journal.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::JOURNAL;

struct Stood {
  Whole frames[FEEDS][SOURCES] = {};
  Whole lost = 0;
  Whole from = 0;
};

Stood stood;
Whole ended = 0;

auto lost() -> Whole { return ring(DEVICE).lost + ring(MIX).lost; }

}  // namespace

void SOUND::JOURNAL::forget() { ACTS::post({.kind = Act::FORGET}); }

void SOUND::JOURNAL::open(const Opening &opening) {
  for (const Feed feed : {DEVICE, MIX})
    for (Whole source = 0; source < SOURCES; ++source)
      ::stood.frames[feed][source] = ring(feed).counts[source].load();
  ::stood.lost = ::lost();
  ::stood.from = ring(DEVICE).stood.load() - opening.lead;
  ACTS::post(
    {.kind = Act::OPEN,
     .opening = opening,
     .from = ::stood.from,
     .number = numbered()});
}

void SOUND::JOURNAL::post(const String &entry) {
  ACTS::post({.kind = Act::ENTRY, .entry = entry});
}

void SOUND::JOURNAL::close() {
  ACTS::post({.kind = Act::CLOSE});
  urge();
}

void SOUND::JOURNAL::settle(Flag kept) {
  ACTS::post({.kind = kept ? Act::KEEP : Act::DROP});
  if (kept) ++::ended;
}

void SOUND::JOURNAL::part() { ACTS::post({.kind = Act::PART}); }

void SOUND::JOURNAL::spend(const String &path) {
  stand();
  ACTS::post({.kind = Act::KEEP, .entry = path});
  ++::ended;
}

void SOUND::JOURNAL::retire() {
  if (std::exchange(::ended, 0) != 0) ACTS::post({.kind = Act::RETIRE});
}

void SOUND::JOURNAL::spare() {
  if (std::exchange(::ended, 0) != 0) ACTS::post({.kind = Act::SPARE});
}

auto SOUND::JOURNAL::GET::frames(Feed feed, Whole source) -> Whole {
  const Whole at = source % SOURCES;
  return ring(feed).counts[at].load() - ::stood.frames[feed][at];
}

auto SOUND::JOURNAL::GET::stood() -> Whole { return ring(DEVICE).stood; }

auto SOUND::JOURNAL::GET::opened() -> Whole { return ::stood.from; }

auto SOUND::JOURNAL::GET::lost() -> Whole { return ::lost() - ::stood.lost; }

auto SOUND::JOURNAL::GET::fault() -> Fault { return faulted().load(); }
