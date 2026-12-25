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
Whole writing = 0;
Whole reading = 2;
Whole counts[GRAPH::FACES] = {};
Whole counted = 0;
Flag standing = false;

const GRAPH::Intake nothing;

void skipped(GRAPH::Intake &intake, Whole done) {
  GRAPH::Handed *end = intake.handed + intake.size;
  const auto old = [=](const GRAPH::Handed &entry) {
    return entry.number <= done;
  };
  intake.size = std::remove_if(intake.handed, end, old) - intake.handed;
}

void taken(GRAPH::Intake &intake, GRAPH::Mark &mark) {
  const Whole done = mark.taken.load(memory_order_relaxed);
  ::skipped(intake, done);
  if (intake.last <= done) return;
  GRAPH::FAULTS::taken(intake.size);
  GRAPH::FAULTS::dropped(intake.last - done - intake.size);
  mark.taken.store(intake.last, memory_order_release);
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

auto SOUND::GRAPH::INTAKE::spent() -> Flag {
  return (::published.load(memory_order_acquire) & ::FRESH) == 0;
}

auto SOUND::GRAPH::INTAKE::taken(const Intake &held) -> Whole {
  return held.mark == nullptr ? 0 : held.mark->taken.load(memory_order_acquire);
}

void SOUND::GRAPH::take() {
  ::standing = (::published.load(memory_order_relaxed) & ::FRESH) != 0;
  if (!::standing) return;
  ::reading = ::published.exchange(::reading, memory_order_acq_rel) & ::INDEX;
  for (Stand *stand : played().stands)
    if (stand->stamps[::reading] == ::counts[::reading])
      ::taken(stand->intakes[::reading], *stand->mark);
}

auto SOUND::GRAPH::PLAN::taken(Whole node) -> const Intake & {
  const Vector<Stand *> &stands = played().stands;
  if (!::standing || node >= stands.size()) return ::nothing;
  if (stands[node]->stamps[::reading] != ::counts[::reading]) return ::nothing;
  return stands[node]->intakes[::reading];
}
