// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <ranges>

#include "graph.intake.hpp"
#include "graph.internal.hpp"

namespace {
using namespace SOUND;

Flag stirred = false;

template <typename Gone>
void shed(GRAPH::Intake &held, Gone gone) {
  GRAPH::Handed *end = held.handed + held.size;
  held.size = std::remove_if(held.handed, end, gone) - held.handed;
}

void settled(GRAPH::Intake &held) {
  const Whole done = GRAPH::INTAKE::taken(held);
  ::shed(
    held, [=](const GRAPH::Handed &entry) { return entry.number <= done; });
}

auto waiting(const GRAPH::Stand &stand) -> Flag {
  return stand.held.last > GRAPH::INTAKE::taken(stand.held);
}

auto every(const GRAPH::Handed &) -> Flag { return true; }

auto dialled(const GRAPH::Handed &entry) -> Flag {
  return entry.out == NONE &&
         entry.edge.kind == AUDIO::PLUGIN::Event::CONTROLLER;
}

void published() {
  const GRAPH::INTAKE::Face face = GRAPH::INTAKE::writing();
  for (GRAPH::Stand *stand : GRAPH::stands()) {
    stand->intakes[face.index] = stand->held;
    stand->stamps[face.index] = face.count;
  }
  ::stirred = false;
  GRAPH::INTAKE::publish();
}

void discarded(Flag (*gone)(const GRAPH::Handed &)) {
  Flag shed = false;
  for (GRAPH::Stand *stand : GRAPH::stands()) {
    const Whole size = stand->held.size;
    ::shed(stand->held, gone);
    shed = shed || stand->held.size != size;
  }
  if (shed) ::published();
}

}  // namespace

auto SOUND::GRAPH::INTAKE::awaited(const Intake &held, Whole parameter)
  -> const Handed * {
  for (const Handed &entry :
       std::views::reverse(std::views::counted(held.handed, held.size))) {
    if (entry.number <= taken(held)) return nullptr;
    if (::dialled(entry) && entry.edge.index == parameter) return &entry;
  }
  return nullptr;
}

void SOUND::GRAPH::INTAKE::renewed(Stand &stand) {
  std::ranges::fill(stand.stamps, 0);
  ::stirred = ::stirred || ::waiting(stand);
}

void SOUND::GRAPH::INTAKE::shifted(Stand &stand, Whole out, Flag gone) {
  ::settled(stand.held);
  if (gone)
    ::shed(stand.held, [=](const Handed &entry) { return entry.out == out; });
  for (Handed &entry : std::views::counted(stand.held.handed, stand.held.size))
    if (entry.out != NONE && entry.out >= out)
      entry.out = gone ? entry.out - 1 : entry.out + 1;
}

void SOUND::GRAPH::append(Stand &stand, const Handed &entry) {
  GRAPH::Intake &held = stand.held;
  ::settled(held);
  if (held.size == GRAPH::SLOTS) {
    std::ranges::copy(held.handed + 1, held.handed + held.size, held.handed);
    --held.size;
  }
  held.handed[held.size] = entry;
  held.handed[held.size++].number = ++held.last;
  ::stirred = true;
  FAULTS::handed();
}

void SOUND::GRAPH::flush() {
  for (Stand *stand : stands()) ::settled(stand->held);
  if (
    ::stirred ||
    (INTAKE::spent() &&
     std::ranges::any_of(stands(), [](auto *one) { return ::waiting(*one); })))
    ::published();
}

void SOUND::GRAPH::discard() { ::discarded(::dialled); }

void SOUND::GRAPH::purge() { ::discarded(::every); }
