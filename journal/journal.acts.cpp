// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "journal.internal.hpp"

namespace {
using namespace SOUND;
using std::memory_order_acquire;
using std::memory_order_relaxed;
using std::memory_order_release;

constexpr Whole ROOM = 4096;

JOURNAL::Act acts[ROOM];
THREADS::Shared<Whole> written{0}, taken{0};
Vector<JOURNAL::Act> waiting;

auto seated(JOURNAL::Act &act) -> Flag {
  const Whole wrote = ::written.load(memory_order_relaxed);
  if (wrote - ::taken.load(memory_order_acquire) >= ::ROOM) return false;
  ::acts[wrote % ::ROOM] = std::move(act);
  ::written.store(wrote + 1, memory_order_release);
  return true;
}

}  // namespace

void SOUND::JOURNAL::ACTS::post(Act act) {
  for (const Feed feed : {DEVICE, MIX})
    act.marks[feed] = ring(feed).written.load(memory_order_acquire);
  ::waiting.push_back(std::move(act));
  Whole gone = 0;
  while (gone < ::waiting.size() && ::seated(::waiting[gone])) ++gone;
  ::waiting.erase(::waiting.begin(), ::waiting.begin() + Integer(gone));
}

auto SOUND::JOURNAL::ACTS::next(Act &act) -> Flag {
  const Whole at = ::taken.load(memory_order_relaxed);
  if (at == ::written.load(memory_order_acquire)) return false;
  act = std::move(::acts[at % ::ROOM]);
  ::taken.store(at + 1, memory_order_release);
  return true;
}
