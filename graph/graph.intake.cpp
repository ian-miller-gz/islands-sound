// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <ranges>

#include "graph.intake.hpp"
#include "graph.internal.hpp"

namespace {
using namespace SOUND;

Whole numbers = 0;
Whole numbered = 0;

void settled(GRAPH::Stand &stand, Whole done) {
  GRAPH::Intake &held = stand.held;
  Whole gone = 0;
  while (gone < held.size && held.handed[gone].number <= done) ++gone;
  for (Whole slot = gone; slot < held.size; ++slot)
    held.handed[slot - gone] = held.handed[slot];
  held.size -= gone;
}

auto pending(const GRAPH::Stand &stand) -> Flag {
  const GRAPH::Intake &held = stand.held;
  return held.size != 0 && held.handed[held.size - 1].number > ::numbered;
}

auto pending() -> Flag {
  for (Whole node = 0; node < GRAPH::held().nodes.size(); ++node)
    if (::pending(GRAPH::stand(node))) return true;
  return false;
}

auto dialled(const GRAPH::Handed &entry) -> Flag {
  return entry.out == NONE &&
         entry.edge.kind == AUDIO::PLUGIN::Event::CONTROLLER;
}

void published() {
  const GRAPH::INTAKE::Face face = GRAPH::INTAKE::writing();
  for (Whole node = 0; node < GRAPH::held().nodes.size(); ++node) {
    GRAPH::Stand &stand = GRAPH::stand(node);
    stand.intakes[face.index] = stand.held;
    stand.stamps[face.index] = face.count;
  }
  ::numbered = ::numbers;
  GRAPH::INTAKE::publish();
}

}  // namespace

auto SOUND::GRAPH::INTAKE::awaited(const Intake &held, Whole parameter)
  -> const Handed * {
  for (const Handed &entry :
       std::views::reverse(std::views::counted(held.handed, held.size))) {
    if (entry.number <= applied()) return nullptr;
    if (::dialled(entry) && entry.edge.index == parameter) return &entry;
  }
  return nullptr;
}

void SOUND::GRAPH::append(Stand &stand, const Handed &entry) {
  ::settled(stand, INTAKE::applied());
  GRAPH::Intake &held = stand.held;
  if (held.size == GRAPH::SLOTS) {
    if (held.handed[0].number > ::numbered) FAULTS::dropped();
    for (Whole slot = 1; slot < GRAPH::SLOTS; ++slot)
      held.handed[slot - 1] = held.handed[slot];
    --held.size;
  }
  held.handed[held.size] = entry;
  held.handed[held.size++].number = ++::numbers;
  FAULTS::handed();
}

void SOUND::GRAPH::flush() {
  const Whole done = INTAKE::applied();
  for (Whole node = 0; node < held().nodes.size(); ++node)
    ::settled(stand(node), done);
  if (::pending()) ::published();
}

void SOUND::GRAPH::discard() {
  Flag shed = false;
  for (Whole node = 0; node < held().nodes.size(); ++node) {
    GRAPH::Intake &held = stand(node).held;
    GRAPH::Handed *end = held.handed + held.size;
    const Whole kept =
      std::remove_if(held.handed, end, ::dialled) - held.handed;
    shed = shed || kept != held.size;
    held.size = kept;
  }
  if (shed) ::published();
}
