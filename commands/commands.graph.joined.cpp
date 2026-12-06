// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../history.hpp"
#include "../transport.hpp"

auto SOUND::COMMANDS::joined(const Wire &wire) -> STRING::Hot {
  const STRING::Hot refused =
    GRAPH::refusal(wire.from, wire.out, wire.to, wire.in);
  if (refused[0] != '\0') return refused;
  if (TRANSPORT::acting()) {
    GRAPH::ACTED::hookup(wire.from, wire.out, wire.to, wire.in);
    return "";
  }
  GRAPH::hookup(wire.from, wire.out, wire.to, wire.in);
  HISTORY::record(
    {.act = "wire", .graph = {.wires = {GRAPH::held().wires.back()}}});
  return "";
}

auto SOUND::COMMANDS::parted(const Vector<Wire> &wires) -> Flag {
  Vector<Wire> cut;
  const Flag acting = TRANSPORT::acting();
  for (const Wire &wire : wires)
    if (
      acting ? GRAPH::ACTED::unwire(wire.from, wire.out, wire.to, wire.in)
             : GRAPH::unwire(wire.from, wire.out, wire.to, wire.in))
      cut.push_back(wire);
  if (cut.empty()) return false;
  if (!acting)
    HISTORY::record(
      {.act = "unwire", .verb = Edit::REMOVED, .graph = {.wires = cut}});
  return true;
}
