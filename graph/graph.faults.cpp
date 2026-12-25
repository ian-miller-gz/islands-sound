// SPDX-License-Identifier: AGPL-3.0-or-later
#include <threads.hpp>

#include "graph.faults.hpp"
#include "graph.retire.hpp"

namespace {
using namespace SOUND;

Whole edits = 0, hands = 0;
THREADS::Shared<Whole> drops{0}, takes{0};

}  // namespace

void SOUND::GRAPH::FAULTS::COUNT::edited() { ++::edits; }
void SOUND::GRAPH::FAULTS::COUNT::handed() { ++::hands; }
void SOUND::GRAPH::FAULTS::COUNT::dropped(Whole events) {
  ::drops.fetch_add(events);
}
void SOUND::GRAPH::FAULTS::COUNT::taken(Whole events) {
  ::takes.fetch_add(events);
}

auto SOUND::GRAPH::FAULTS::read() -> Counts {
  return {::edits, ::hands, ::drops.load(), ::takes.load()};
}
