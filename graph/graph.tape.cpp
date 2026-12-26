// SPDX-License-Identifier: AGPL-3.0-or-later
#include <threads.hpp>

#include "graph.internal.hpp"

namespace {
using namespace SOUND;
using std::memory_order_acquire;
using std::memory_order_relaxed;
using std::memory_order_release;

THREADS::Shared<Whole> face{0};
THREADS::Shared<Whole> taken{0};
Whole counts[2] = {0, 0};
Whole plans[2] = {0, 0};
Whole counted = 0;
Whole writing = 0;
Whole reading = 0;

auto run(Whole node, Whole out) -> const GRAPH::Run * {
  const Vector<GRAPH::Stand *> &stands = GRAPH::played().stands;
  if (node >= stands.size()) return nullptr;
  const Vector<GRAPH::Run> &runs = stands[node]->tapes[::reading].runs;
  return out < runs.size() ? &runs[out] : nullptr;
}

}  // namespace

auto SOUND::GRAPH::written(Stand &stand) -> Tape & {
  return stand.tapes[::writing];
}

auto SOUND::GRAPH::walked(const Stand &stand) -> const Tape & {
  return stand.tapes[::reading];
}

auto SOUND::GRAPH::published(const Stand &stand) -> const Tape & {
  return stand.tapes[::face.load(memory_order_relaxed)];
}

auto SOUND::GRAPH::spare() -> Flag {
  if (::taken.load(memory_order_acquire) != ::counted) return false;
  ::writing = 1 - ::face.load(memory_order_relaxed);
  return true;
}

void SOUND::GRAPH::publish() {
  ::counts[::writing] = ++::counted;
  ::plans[::writing] = PLAN::due();
  ::face.store(::writing, memory_order_release);
}

auto SOUND::GRAPH::awaits(Whole plan) -> Flag {
  return plan < ::plans[::face.load(memory_order_acquire)];
}

auto SOUND::GRAPH::adopt(Whole plan) -> Flag {
  const Whole live = ::face.load(memory_order_acquire);
  if (plan < ::plans[live]) return false;
  const Flag fresh = ::counts[live] != ::taken.load(memory_order_relaxed);
  ::reading = live;
  ::taken.store(::counts[live], memory_order_release);
  return fresh;
}

auto SOUND::GRAPH::PLAN::developed(Whole node, Whole out)
  -> const Vector<AUDIO::PLUGIN::Event> & {
  static const Vector<AUDIO::PLUGIN::Event> nothing;
  const Run *held = ::run(node, out);
  return held == nullptr ? nothing : held->developed;
}

auto SOUND::GRAPH::PLAN::laid(Whole node, Whole out)
  -> const Vector<Excerpt> & {
  static const Vector<Excerpt> nothing;
  const Run *held = ::run(node, out);
  return held == nullptr ? nothing : held->laid;
}
