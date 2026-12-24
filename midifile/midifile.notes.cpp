// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <array>
#include <deque>

#include "midifile.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::MIDIFILE;

constexpr Whole PITCHES = 128;

struct Held {
  const Clock &clock;
  Vector<Note> notes;
  std::array<std::deque<Whole>, PITCHES> open;

  void strike(const Edge &edge) {
    open[edge.first].push_back(notes.size());
    notes.push_back(
      {.pitch = edge.first,
       .at = clock(edge.at),
       .velocity = Float(edge.second) / FULL});
  }

  void release(Whole pitch, Whole tick) {
    if (open[pitch].empty()) return;
    Note &note = notes[open[pitch].front()];
    open[pitch].pop_front();
    note.length = std::max(Whole{1}, clock(tick) - note.at);
  }

  void release(Whole tick) {
    for (Whole pitch = 0; pitch < ::PITCHES; ++pitch)
      while (!open[pitch].empty()) release(pitch, tick);
  }
};

auto silencing(const Edge &edge) -> Flag {
  return edge.status == CONTROL &&
         (edge.first == SILENCE || edge.first >= RELEASE);
}

auto before(const Note &one, const Note &other) -> Flag {
  if (one.at != other.at) return one.at < other.at;
  if (one.pitch != other.pitch) return one.pitch < other.pitch;
  return one.length > other.length;
}

auto twin(const Note &one, const Note &other) -> Flag {
  return one.at == other.at && one.pitch == other.pitch;
}

}  // namespace

auto SOUND::MIDIFILE::notes(
  const Vector<Edge> &edges, Whole ends, const Clock &clock) -> Vector<Note> {
  Held held{.clock = clock, .notes = {}, .open = {}};
  for (const Edge &edge : edges) {
    if (edge.status == ON && edge.second != 0) held.strike(edge);
    if (edge.status == OFF || (edge.status == ON && edge.second == 0))
      held.release(edge.first, edge.at);
    if (::silencing(edge)) held.release(edge.at);
  }
  held.release(ends);
  std::ranges::stable_sort(held.notes, ::before);
  const auto spare = std::ranges::unique(held.notes, ::twin);
  held.notes.erase(spare.begin(), spare.end());
  return held.notes;
}
