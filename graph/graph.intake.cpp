// SPDX-License-Identifier: AGPL-3.0-or-later
#include <threads.hpp>

#include "graph.internal.hpp"

namespace {
using namespace SOUND;
using std::memory_order_acquire;
using std::memory_order_relaxed;
using std::memory_order_release;

THREADS::Shared<Whole> face{0};
THREADS::Shared<Whole> spent{0};
Whole counts[2] = {0, 0};
Whole counted = 0;
Whole reading = 0;
Flag standing = false;

const GRAPH::Intake nothing;

auto acknowledged() -> Flag {
  return ::spent.load(memory_order_acquire) == ::counted;
}

void settled() {
  if (!::acknowledged()) return;
  for (Whole node = 0; node < GRAPH::held().nodes.size(); ++node) {
    GRAPH::Stand &stand = GRAPH::stand(node);
    GRAPH::Intake &held = stand.held;
    for (Whole slot = stand.sent; slot < held.size; ++slot)
      held.handed[slot - stand.sent] = held.handed[slot];
    held.size -= stand.sent;
    stand.sent = 0;
  }
}

auto pending() -> Flag {
  for (Whole node = 0; node < GRAPH::held().nodes.size(); ++node)
    if (GRAPH::stand(node).held.size != GRAPH::stand(node).sent) return true;
  return false;
}

}  // namespace

void SOUND::GRAPH::append(Stand &stand, const Handed &entry) {
  ::settled();
  GRAPH::Intake &held = stand.held;
  if (held.size == GRAPH::SLOTS) {
    for (Whole slot = 1; slot < GRAPH::SLOTS; ++slot)
      held.handed[slot - 1] = held.handed[slot];
    --held.size;
    if (stand.sent != 0)
      --stand.sent;
    else
      FAULTS::dropped();
  }
  held.handed[held.size++] = entry;
  FAULTS::handed();
}

void SOUND::GRAPH::flush(Flag alone) {
  if (!alone && !::acknowledged()) return;
  ::settled();
  if (!::pending()) return;
  const Whole live = ::face.load(memory_order_relaxed);
  for (Whole node = 0; node < held().nodes.size(); ++node) {
    Stand &stand = GRAPH::stand(node);
    stand.intakes[1 - live] = stand.held;
    stand.stamps[1 - live] = ::counted + 1;
    stand.sent = stand.held.size;
  }
  ::counts[1 - live] = ++::counted;
  ::face.store(1 - live, memory_order_release);
}

void SOUND::GRAPH::take() {
  const Whole live = ::face.load(memory_order_acquire);
  ::reading = live;
  ::standing = ::counts[live] != ::spent.load(memory_order_relaxed);
  if (!::standing) return;
  ::spent.store(::counts[live], memory_order_release);
  for (const Stand *stand : played().stands)
    if (stand->stamps[live] == ::counts[live])
      FAULTS::taken(stand->intakes[live].size);
}

auto SOUND::GRAPH::PLAN::taken(Whole node) -> const Intake & {
  const Vector<Stand *> &stands = played().stands;
  if (!::standing || node >= stands.size()) return ::nothing;
  if (stands[node]->stamps[::reading] != ::counts[::reading]) return ::nothing;
  return stands[node]->intakes[::reading];
}
