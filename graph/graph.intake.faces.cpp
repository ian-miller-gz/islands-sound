// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <threads.hpp>

#include "graph.intake.hpp"
#include "graph.internal.hpp"

namespace {
using namespace SOUND;
using std::memory_order_acq_rel;
using std::memory_order_acquire;
using std::memory_order_relaxed;
using std::memory_order_release;

constexpr Whole INDEX = 3;
constexpr Whole FRESH = INDEX + 1;

THREADS::Shared<Whole> published{1};
THREADS::Shared<Whole> applied{0};
Whole writing = 0;
Whole reading = 2;
Whole counts[GRAPH::FACES] = {};
Whole counted = 0;
Whole done = 0;
Flag standing = false;

const GRAPH::Intake nothing;

auto skipped(GRAPH::Intake &intake) -> Whole {
  Whole kept = 0;
  Whole top = ::done;
  for (Whole slot = 0; slot < intake.size; ++slot) {
    if (intake.handed[slot].number <= ::done) continue;
    top = std::max(top, intake.handed[slot].number);
    intake.handed[kept++] = intake.handed[slot];
  }
  intake.size = kept;
  return top;
}

}  // namespace

auto SOUND::GRAPH::INTAKE::writing() -> Face {
  return {::writing, ::counted + 1};
}

void SOUND::GRAPH::INTAKE::publish() {
  ::counts[::writing] = ++::counted;
  ::writing =
    ::published.exchange(::writing | ::FRESH, memory_order_acq_rel) & ::INDEX;
}

auto SOUND::GRAPH::INTAKE::applied() -> Whole {
  return ::applied.load(memory_order_acquire);
}

void SOUND::GRAPH::take() {
  ::standing = (::published.load(memory_order_relaxed) & ::FRESH) != 0;
  if (!::standing) return;
  ::reading = ::published.exchange(::reading, memory_order_acq_rel) & ::INDEX;
  Whole top = ::done;
  for (Stand *stand : played().stands) {
    if (stand->stamps[::reading] != ::counts[::reading]) continue;
    top = std::max(top, ::skipped(stand->intakes[::reading]));
    FAULTS::taken(stand->intakes[::reading].size);
  }
  ::done = top;
  ::applied.store(::done, memory_order_release);
}

auto SOUND::GRAPH::PLAN::taken(Whole node) -> const Intake & {
  const Vector<Stand *> &stands = played().stands;
  if (!::standing || node >= stands.size()) return ::nothing;
  if (stands[node]->stamps[::reading] != ::counts[::reading]) return ::nothing;
  return stands[node]->intakes[::reading];
}
