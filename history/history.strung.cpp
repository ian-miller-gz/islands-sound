// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../graph.hpp"
#include "history.internal.hpp"

namespace {
using namespace SOUND;

struct Strands {
  Vector<Wire> wires, slack;
};

Strands began, last;
Whole joined = NONE;

void lost(
  const Vector<Wire> &stood, const Vector<Wire> &stands, Flag loose,
  Vector<Strung> &gone) {
  for (Whole place = 0; place < stood.size(); ++place)
    if (!std::ranges::contains(stands, stood[place]))
      gone.push_back({stood[place], place, loose});
}

}  // namespace

void SOUND::HISTORY::strung() {
  ::last = {GRAPH::held().wires, GRAPH::held().slack};
  ::joined = NONE;
}

auto SOUND::HISTORY::strung(Whole arc) -> Vector<Strung> {
  if (arc == NONE || arc != ::joined) ::began = ::last;
  strung();
  ::joined = arc;
  Vector<Strung> gone;
  ::lost(::began.wires, ::last.wires, false, gone);
  ::lost(::began.slack, ::last.slack, true, gone);
  return gone;
}

void SOUND::HISTORY::placed(Vector<Placed> &into, const Vector<Placed> &from) {
  const Vector<Placed> before = into;
  for (Placed one : from) {
    for (const Placed &held : before) one.place += held.place <= one.place;
    into.push_back(one);
  }
  std::ranges::stable_sort(into, {}, &Placed::place);
}
