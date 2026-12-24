// SPDX-License-Identifier: AGPL-3.0-or-later
#include <ranges>

#include "../commands.hpp"
#include "../graph.hpp"
#include "../history.hpp"
#include "commands.history.hpp"
#include "commands.history.walk.hpp"

void SOUND::COMMANDS::rewired(
  SHELL::Session &session, const Edit &edit, Flag back, Edit &shed) {
  const Graph &parted = edit.parted;
  if (back) {
    if (!parted.nodes.empty()) stand(session, {.nodes = parted.nodes});
    return WALK::wired(parted.wires);
  }
  WALK::cut(parted.wires);
  for (Whole one = parted.nodes.size(); one > 0; --one)
    unseated(parted.nodes[one - 1].name, shed);
}

void SOUND::COMMANDS::WALK::wired(const Vector<Wire> &wires) {
  for (const Wire &wire : wires)
    GRAPH::hookup(wire.from, wire.out, wire.to, wire.in);
}

void SOUND::COMMANDS::WALK::cut(const Vector<Wire> &wires) {
  for (const Wire &wire : wires | std::views::reverse)
    GRAPH::unwire(wire.from, wire.out, wire.to, wire.in);
}

void SOUND::COMMANDS::WALK::unwired(const Vector<Wire> &wires) {
  for (const Wire &wire : wires | std::views::reverse)
    if (!GRAPH::unwire(wire.from, wire.out, wire.to, wire.in))
      GRAPH::untie(wire);
}

void SOUND::COMMANDS::WALK::tightened(const Edit &edit) {
  for (const Wire &wire : edit.graph.slack) GRAPH::untie(wire);
  const Vector<Wire> loose = GRAPH::held().slack;
  wired(edit.parted.wires);
  for (Whole one = 0; one < loose.size(); ++one) GRAPH::relax(loose[one], one);
}

void SOUND::COMMANDS::WALK::slackened(const Edit &edit) {
  for (const Wire &wire : edit.graph.slack) GRAPH::relax(wire);
}

void SOUND::COMMANDS::WALK::strung(const Edit &edit) {
  for (const Strung &one : edit.strung)
    if (one.loose)
      GRAPH::relax(one.wire, one.place);
    else
      GRAPH::shift(one.wire, one.place);
}
