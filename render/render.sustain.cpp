// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <map>
#include <utility>

#include "../control.hpp"
#include "render.governs.hpp"
#include "render.internal.hpp"

namespace {
using namespace SOUND;

using Seat = std::pair<String, Whole>;

struct Hold {
  Whole down = 0, up = NONE;
};

using Holds = std::map<Seat, Vector<Hold>>;

auto held(const Vector<TIMELINE::Sent> &turns) -> Holds {
  Holds holds;
  for (const TIMELINE::Sent &turn : turns) {
    if (turn.kind != KIND::CONTROL || turn.number != CONTROL::PEDAL) continue;
    if (!RENDER::governs(turn.track, turn.lane).empty()) continue;
    Vector<Hold> &run =
      holds[{turn.root, GRAPH::GET::channel(turn.root, turn.lane)}];
    const Flag down = turn.value >= Float(CONTROL::HALF);
    const Flag stands = !run.empty() && run.back().up == NONE;
    if (down && !stands) run.push_back({.down = turn.at});
    if (!down && stands) run.back().up = turn.at;
  }
  return holds;
}

auto lifted(const Vector<Hold> &run, Whole at, Whole ends) -> Whole {
  const auto past = std::ranges::upper_bound(run, at, {}, &Hold::down);
  if (past == run.begin()) return at;
  const Whole up = std::min(std::prev(past)->up, ends);
  return std::max(at, up);
}

}  // namespace

auto SOUND::RENDER::sustained(
  Vector<TIMELINE::Sounding> notes, const Vector<TIMELINE::Sent> &turns,
  Whole ends) -> Vector<TIMELINE::Sounding> {
  const Holds holds = ::held(turns);
  if (holds.empty()) return notes;
  for (TIMELINE::Sounding &note : notes) {
    const auto run =
      holds.find({note.root, GRAPH::GET::channel(note.root, note.lane)});
    if (run != holds.end())
      note.length =
        ::lifted(run->second, note.at + note.length, ends) - note.at;
  }
  TIMELINE::parted(notes);
  return notes;
}
