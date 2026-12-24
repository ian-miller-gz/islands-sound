// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "control.internal.hpp"

namespace {
using namespace SOUND;
using CONTROL::Entry;
using CONTROL::Live;

constexpr Whole ROOM = 64;

void kept(Live &live, const Entry &entry, Whole arrived) {
  if (entry.kind == Entry::LIFTED) {
    std::erase_if(live.early, [&](const CONTROL::Early &one) {
      return one.entry.number == entry.number;
    });
    return;
  }
  if (!live.armed || arrived == NONE || live.early.size() >= ::ROOM) return;
  live.early.push_back({entry, arrived});
}

}  // namespace

void SOUND::CONTROL::strike(Whole seat, const Struck &struck) {
  Live &live = standing();
  const Entry entry = {
    .kind = Entry::STRUCK,
    .seat = seat,
    .number = struck.edge.index,
    .at = live.taking ? reached(live, struck.arrived) : 0,
    .value = struck.edge.value};
  live.taking ? note(entry) : ::kept(live, entry, struck.arrived);
}

void SOUND::CONTROL::lift(const Struck &struck) {
  Live &live = standing();
  const Entry entry = {
    .kind = Entry::LIFTED,
    .number = struck.edge.index,
    .at = live.taking ? reached(live, struck.arrived) : 0};
  live.taking ? note(entry) : ::kept(live, entry, struck.arrived);
}

void SOUND::CONTROL::dial(Whole seat, const Heard &heard) {
  Live &live = standing();
  if (!live.taking) return;
  note(
    {.kind = Entry::DIALLED,
     .seat = seat,
     .number = heard.message.first,
     .at = reached(live, arrival(heard.message)),
     .value = Float(heard.message.second) / Float(LOUDEST)});
}
