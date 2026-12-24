// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../commands.hpp"
#include "commands.graph.wire.hpp"

namespace {
using namespace SOUND;

constexpr Whole ARGUMENTS = 5;

auto parsed(const Vector<String> &arguments) -> Wire {
  return {
    arguments[1], COMMANDS::counted(arguments[2]), arguments[3],
    COMMANDS::counted(arguments[4])};
}

}  // namespace

void SOUND::COMMANDS::wire(SHELL::Session &session) {
  if (session.arguments.size() < ::ARGUMENTS)
    return session.print("wire <from> <out> <to> <in>");
  if (!numbered(session, 2) || !numbered(session, 4)) return;
  const Wire wire = ::parsed(session.arguments);
  const STRING::Hot refused = joined(wire);
  if (refused[0] != '\0')
    return session.print(std::format("wire refused: {}", refused));
  session.print(wired("wire", GRAPH::held().wires.back()));
}

void SOUND::COMMANDS::unwire(SHELL::Session &session) {
  if (session.arguments.size() < ::ARGUMENTS)
    return session.print("unwire <from> <out> <to> <in>");
  if (!numbered(session, 2) || !numbered(session, 4)) return;
  const Wire wire = ::parsed(session.arguments);
  if (!parted({wire})) return session.print("unwire refused: no such wire");
  session.print(
    std::format("unwired {} {} {} {}", wire.from, wire.out, wire.to, wire.in));
}
