// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "graph.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::WIRED::CELL;
using VIEWS::WIRED::deep;
using VIEWS::WIRED::Seen;
using VIEWS::WIRED::WIDE;

using VIEWS::WIRED::SPAN;

auto crowded(
  const GUI::Position &at, Float tall, const Vector<Seen> &seen,
  const String &page) -> Float {
  const Vector<Node> &nodes = GRAPH::held().nodes;
  Float under = Float(NONE);
  for (Whole box = 0; box < nodes.size(); ++box) {
    const Berth berth = GRAPH::berth(nodes[box].name, page);
    if (!seen[box].stands || berth.across == Float(NONE)) continue;
    const Float foot = berth.down + ::deep(nodes[box]);
    if (at.x >= berth.across + ::WIDE || berth.across >= at.x + ::WIDE)
      continue;
    if (at.y >= foot || berth.down >= at.y + tall) continue;
    under = under == Float(NONE) ? foot : std::max(under, foot);
  }
  return under;
}

}  // namespace

auto SOUND::VIEWS::WIRED::cleared(
  GUI::Position at, Float tall, const Vector<Seen> &seen, const String &page,
  Float top, Float foot) -> GUI::Position {
  for (Whole step = 0; step <= seen.size(); ++step) {
    if (at.y + tall > foot) at = {at.x + ::SPAN, top + ::CELL};
    const Float under = ::crowded(at, tall, seen, page);
    if (under == Float(NONE)) return at;
    at = {at.x, under + ::CELL};
  }
  return at;
}
