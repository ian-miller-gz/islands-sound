// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>

#include "control.take.hpp"

namespace {
using namespace SOUND;
using CONTROL::Entry;
using CONTROL::Played;
using CONTROL::Take;

void lift(Take &take, Played note, Whole at) {
  note.length = at > note.at ? at - note.at : 0;
  take.notes.push_back(note);
}

void lifted(Take &take, const Entry &entry, Flag everywhere) {
  Vector<Played> left;
  for (const Played &note : take.held)
    if (note.pitch == entry.number && (everywhere || note.seat == entry.seat))
      ::lift(take, note, entry.at);
    else
      left.push_back(note);
  take.held = left;
}

void struck(Take &take, const Entry &entry) {
  ::lifted(take, entry, false);
  take.held.push_back(
    {.seat = entry.seat,
     .pitch = entry.number,
     .at = entry.at,
     .velocity = entry.value});
}

void loosed(Take &take, const Entry &entry) { ::lifted(take, entry, true); }

void turned(Take &take, const Entry &entry) {
  take.turned.push_back(
    {{entry.node, entry.number},
     entry.at,
     entry.value,
     entry.kind == Entry::LEFT});
}

void dialled(Take &take, const Entry &entry) {
  take.dialled.push_back({entry.seat, entry.number, entry.at, entry.value});
}

void passed(Take &take, const Entry &entry) {
  take.passes.push_back({entry.at, entry.number});
}

void reached(Take &take, const Entry &entry) {
  take.frames = entry.at;
  take.lag = Integer(entry.value);
}

void shifted(Take &take, const Entry &entry) {
  take.shift = Integer(entry.value);
}

void (*const TAKERS[])(Take &, const Entry &) = {
  ::struck,  ::loosed, ::turned,  ::turned,
  ::dialled, ::passed, ::reached, ::shifted};

}  // namespace

void SOUND::CONTROL::put(Take &take, const Entry &entry) {
  if (entry.kind < std::size(::TAKERS)) ::TAKERS[entry.kind](take, entry);
}

void SOUND::CONTROL::sealed(Take &take) {
  for (const Played &note : take.held)
    ::lift(take, note, std::max(take.frames, note.at));
  take.held.clear();
}
